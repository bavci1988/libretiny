/* Copyright (c) Kuba Szczodrzyński 2023-02-27. */

#include <libretiny.h>
#include <sdk_private.h>

#include <fal.h>
#include <uf2ota/uf2ota.h>

// The bootloader (Beken ARMINO "normal_bootloader", also used by Tuya) applies an update
// stored in the 'download' partition, written by uf2ota. Depending on the board:
// - diff2ya (BK7236, BK7238): Tuya's compressed full app image ("LZCP"), requested by the
//   "manage info" block in the 'diff2ya' partition; the bootloader verifies its CRC32.
// - RBL (BK7239N): RT-Thread OTA package ("RBL\0" header, gzip, AES-256); the bootloader
//   checks the header and body CRC32 and the hash of the decoded image.

#define DIFF2YA_MAGIC 0x004D4D4D // "MMM\0", little-endian
#define RBL_MAGIC	  0x004C4252 // "RBL\0", little-endian

#if LT_BKOTA_FORMAT_RBL
#define OTA_MAGIC RBL_MAGIC
#else
#define OTA_MAGIC DIFF2YA_MAGIC
#endif

// The bootloader keeps its own partition table (FAL entries of 64 bytes, magic "01PE") in its
// partition, with CRC16 after every 32 bytes. Bootloaders of different vendors put 'download'
// at different offsets (Tuya T7: 0x242000 or 0x264000), so the offset it uses wins over
// the board's built-in layout, as long as it overlaps no other partition.
#define BOOT_PART_MAGIC		 0x45503130
#define BOOT_PART_SCAN_START 0x8000 // logical address, without CRC bytes
#define BOOT_PART_SCAN_END	 0x10000
#define BOOT_PART_ENTRY_SIZE 64

typedef struct {
	uint32_t magic;
	char name[24];
	char flash_name[24];
	uint32_t offset;
	uint32_t len;
	uint32_t reserved;
} boot_part_t;

static uint32_t download_offset = FLASH_DOWNLOAD_OFFSET;
static uint32_t download_length = FLASH_DOWNLOAD_LENGTH;

#if LT_BKOTA_FORMAT_RBL
static bool download_checked = false;

static bool boot_part_read(uint32_t addr, boot_part_t *entry) {
	uint8_t *data = (uint8_t *)entry;
	// the entry spans two 32-byte CRC blocks
	for (uint32_t i = 0; i < BOOT_PART_ENTRY_SIZE; i += 32) {
		uint32_t phys = (addr + i) / 32 * 34;
		if (lt_flash_read(phys, data + i, 32) != 32)
			return false;
	}
	return true;
}

static bool download_overlaps_partition(uint32_t offset, uint32_t length) {
	size_t count;
	const struct fal_partition *table = fal_get_partition_table(&count);
	for (size_t i = 0; i < count; i++) {
		const struct fal_partition *part = &table[i];
		if (strcmp(part->name, "download") == 0 || strcmp(part->name, "root") == 0)
			continue;
		if (offset < part->offset + part->len && part->offset < offset + length)
			return true;
	}
	return false;
}
#endif

static void download_check(void) {
#if LT_BKOTA_FORMAT_RBL
	// diff2ya: the "manage info" block holds the build-time offset, so it can't move
	if (download_checked)
		return;
	download_checked = true;

	boot_part_t entry;
	for (uint32_t addr = BOOT_PART_SCAN_START; addr < BOOT_PART_SCAN_END; addr += 32) {
		uint32_t magic;
		if (lt_flash_read(addr / 32 * 34, (uint8_t *)&magic, sizeof(magic)) != sizeof(magic))
			return;
		if (magic != BOOT_PART_MAGIC || !boot_part_read(addr, &entry))
			continue;
		entry.name[sizeof(entry.name) - 1] = '\0';
		if (strcmp(entry.name, "download") != 0)
			continue;
		if (entry.offset == download_offset && entry.len == download_length)
			return;
		if (entry.len == 0 || entry.offset % 0x1000 || entry.len % 0x1000 || entry.offset + entry.len > FLASH_LENGTH ||
			download_overlaps_partition(entry.offset, entry.len)) {
			LT_WM(
				OTA,
				"Bootloader 'download' 0x%06lX+0x%lX unusable, keeping 0x%06lX",
				entry.offset,
				entry.len,
				download_offset
			);
			return;
		}
		LT_IM(OTA, "Using bootloader's 'download' 0x%06lX+0x%lX", entry.offset, entry.len);
		download_offset = entry.offset;
		download_length = entry.len;
		return;
	}
#endif
}

lt_ota_type_t lt_ota_get_type() {
	return OTA_TYPE_SINGLE;
}

bool lt_ota_is_valid(uint8_t index) {
	if (index != 0)
		return false;
	download_check();
	// check download image header
	uint32_t magic;
	lt_flash_read(download_offset, (uint8_t *)&magic, 4);
	return magic == OTA_MAGIC;
}

uint8_t lt_ota_dual_get_current() {
	return 0;
}

uint8_t lt_ota_dual_get_stored() {
	return 0;
}

void lt_ota_set_write_protect(uf2_ota_t *uf2) {
	download_check();
	if (download_offset == FLASH_DOWNLOAD_OFFSET && download_length == FLASH_DOWNLOAD_LENGTH)
		return;
	// point uf2ota's 'download' partition to the bootloader's one
	size_t size					= uf2->part_table_len * sizeof(struct fal_partition);
	struct fal_partition *table = malloc(size);
	if (!table)
		return;
	memcpy(table, uf2->part_table, size);
	for (uint32_t i = 0; i < uf2->part_table_len; i++) {
		if (strcmp(table[i].name, "download") == 0) {
			table[i].offset = download_offset;
			table[i].len	= download_length;
		}
	}
	if (uf2->part_table_copied)
		free(uf2->part_table);
	uf2->part_table		   = table;
	uf2->part_table_copied = true;
}

bool lt_ota_switch(bool revert) {
	if (!lt_ota_is_valid(0))
		// no valid "download" image
		// - return false when trying to activate
		// - return true when trying to revert
		return revert;
	if (revert) {
		// remove the update request and the "download" image
#ifdef FLASH_DIFF2YA_OFFSET
		if (!lt_flash_erase_block(FLASH_DIFF2YA_OFFSET))
			return false;
#endif
		return lt_flash_erase_block(download_offset);
	}
	return true;
}

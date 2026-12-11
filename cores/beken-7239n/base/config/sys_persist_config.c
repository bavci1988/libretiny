#include "sys_persist_config.h"
#include "components/log.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

#ifndef SYS_PERSIST_CONFIG_LOG
#define SYS_PERSIST_CONFIG_LOG(...) BK_LOGI("sys_persist", __VA_ARGS__)
#endif

/* External declaration for crc32 function */
extern uint32_t crc32(const uint8_t *frame, size_t frame_len);

/* Base-address getters (generated from CSV spaces) */
sys_persist_hdr_t *get_sys_persist_hdr(void)
{
    return (sys_persist_hdr_t *)SYS_PERSIST_CONFIG_HDR_BASE;
}

sys_persist_sys_t *get_sys_persist_sys(void)
{
    return (sys_persist_sys_t *)SYS_PERSIST_CONFIG_SYS_BASE;
}

sys_persist_trx_t *get_sys_persist_trx(void)
{
    return (sys_persist_trx_t *)SYS_PERSIST_CONFIG_TRX_BASE;
}

sys_persist_rc_t *get_sys_persist_rc(void)
{
    return (sys_persist_rc_t *)SYS_PERSIST_CONFIG_RC_BASE;
}

sys_persist_pm_t *get_sys_persist_pm(void)
{
    return (sys_persist_pm_t *)SYS_PERSIST_CONFIG_PM_BASE;
}

sys_persist_rf_config_t *get_sys_persist_rf_config(void)
{
    return (sys_persist_rf_config_t *)SYS_PERSIST_CONFIG_RF_CONFIG;
}

/* 解析TLV的API */
sys_persist_tlv_t *sys_persist_get_tlv(uint16_t type)
{
    sys_persist_tlv_t *tlv = (sys_persist_tlv_t *)SYS_PERSIST_CONFIG_TLV_BASE;
    uint16_t num = *(uint16_t *)((uint8_t *)tlv + 8); /* 假设num在offset 8 */
    
    uint8_t *p = (uint8_t *)tlv + 10; /* 跳过name和num */
    for (uint16_t i = 0; i < num; i++) {
        sys_persist_tlv_t *entry = (sys_persist_tlv_t *)p;
        if (entry->type == type) {
            return entry;
        }
        p += sizeof(uint16_t) * 2 + entry->length; /* type + length + data */
    }
    return NULL;
}

reg_mask_value_tlv_t *sys_persist_get_reg_mask_value_tlv(uint16_t type)
{
    sys_persist_tlv_t *tlv = (sys_persist_tlv_t *)SYS_PERSIST_CONFIG_TLV_BASE;
    uint16_t num = *(uint16_t *)((uint8_t *)tlv + 8); /* 假设num在offset 8 */
    
    uint8_t *p = (uint8_t *)tlv + 10; /* 跳过name和num */
    for (uint16_t i = 0; i < num; i++) {
        reg_mask_value_tlv_t *rmv_tlv = (reg_mask_value_tlv_t *)p;
        if (rmv_tlv->type == type) {
            return rmv_tlv;
        }
        p += sizeof(uint16_t) * 2 + rmv_tlv->length; /* type + length + data */
    }
    return NULL;
}

/* 校验CRC的API */
int sys_persist_check_crc(void)
{
    uint8_t *config_base = (uint8_t *)SYS_PERSIST_CONFIG_FLASH_OFFSET;
    uint32_t stored_crc;
    uint32_t calculated_crc;
    uint8_t crc_data[CONFIG_SYS_PERSIST_ALIGNED_SIZE];
    uint32_t crc_data_len = 0;
    uint32_t i;
    
    /* 读取存储的CRC值 */
    stored_crc = *(uint32_t *)(config_base + 4);

    /* 构建CRC数据：排除magic和crc字段的所有数据 */
    /* Skip magic field: offset 0, size 4 */
    /* Skip crc field: offset 4, size 4 */
    for (i = 0; i < CONFIG_SYS_PERSIST_ALIGNED_SIZE; i++) {
        /* Skip magic field range */
        if (i >= 0 && i < 0 + 4) {
            continue;
        }
        /* Skip crc field range */
        if (i >= 4 && i < 4 + 4) {
            continue;
        }
        crc_data[crc_data_len++] = config_base[i];
    }

    /* 计算CRC32 */
    /* Note: crc32 function from wpa_supplicant uses u32/u8 types, which are typically uint32_t/uint8_t */
    calculated_crc = (uint32_t)crc32((const uint8_t *)crc_data, (size_t)crc_data_len);
    
    /* 比较计算出的CRC和存储的CRC */
    if (calculated_crc == stored_crc) {
        return 0; /* CRC校验成功 */
    } else {
        return -1; /* CRC校验失败 */
    }
}

#ifdef CONFIG_PERSIST_CONFIG_CLI

/* Dump sys_persist_hdr */
void sys_persist_dump_hdr(void)
{
    sys_persist_hdr_t *cfg = (sys_persist_hdr_t *)SYS_PERSIST_CONFIG_HDR_BASE;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_hdr ===\n");
    SYS_PERSIST_CONFIG_LOG("  magic: 0x%08X\n", cfg->magic);
    SYS_PERSIST_CONFIG_LOG("  crc32: 0x%08X\n", cfg->crc32);
    SYS_PERSIST_CONFIG_LOG("  version: 0x%08X\n", cfg->version);
    SYS_PERSIST_CONFIG_LOG("  date: 0x%08X\n", cfg->date);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 16);
}

/* Dump sys_persist_sys */
void sys_persist_dump_sys(void)
{
    sys_persist_sys_t *cfg = (sys_persist_sys_t *)SYS_PERSIST_CONFIG_SYS_BASE;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_sys ===\n");
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", cfg->sys);
    SYS_PERSIST_CONFIG_LOG("  r0: 0x%08X\n", cfg->r0);
    SYS_PERSIST_CONFIG_LOG("  r1: 0x%08X\n", cfg->r1);
    SYS_PERSIST_CONFIG_LOG("  r2: 0x%08X\n", cfg->r2);
    SYS_PERSIST_CONFIG_LOG("  r3: 0x%08X\n", cfg->r3);
    SYS_PERSIST_CONFIG_LOG("  r4: 0x%08X\n", cfg->r4);
    SYS_PERSIST_CONFIG_LOG("  r5: 0x%08X\n", cfg->r5);
    SYS_PERSIST_CONFIG_LOG("  r6: 0x%08X\n", cfg->r6);
    SYS_PERSIST_CONFIG_LOG("  r7: 0x%08X\n", cfg->r7);
    SYS_PERSIST_CONFIG_LOG("  r8: 0x%08X\n", cfg->r8);
    SYS_PERSIST_CONFIG_LOG("  r9: 0x%08X\n", cfg->r9);
    SYS_PERSIST_CONFIG_LOG("  r10: 0x%08X\n", cfg->r10);
    SYS_PERSIST_CONFIG_LOG("  r11: 0x%08X\n", cfg->r11);
    SYS_PERSIST_CONFIG_LOG("  r12: 0x%08X\n", cfg->r12);
    SYS_PERSIST_CONFIG_LOG("  r13: 0x%08X\n", cfg->r13);
    SYS_PERSIST_CONFIG_LOG("  r14: 0x%08X\n", cfg->r14);
    SYS_PERSIST_CONFIG_LOG("  r15: 0x%08X\n", cfg->r15);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 24);
}

/* Dump sys_persist_trx */
void sys_persist_dump_trx(void)
{
    sys_persist_trx_t *cfg = (sys_persist_trx_t *)SYS_PERSIST_CONFIG_TRX_BASE;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_trx ===\n");
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", cfg->trx);
    SYS_PERSIST_CONFIG_LOG("  r0: 0x%08X\n", cfg->r0);
    SYS_PERSIST_CONFIG_LOG("  r1: 0x%08X\n", cfg->r1);
    SYS_PERSIST_CONFIG_LOG("  r2: 0x%08X\n", cfg->r2);
    SYS_PERSIST_CONFIG_LOG("  r3: 0x%08X\n", cfg->r3);
    SYS_PERSIST_CONFIG_LOG("  r4: 0x%08X\n", cfg->r4);
    SYS_PERSIST_CONFIG_LOG("  r5: 0x%08X\n", cfg->r5);
    SYS_PERSIST_CONFIG_LOG("  r6: 0x%08X\n", cfg->r6);
    SYS_PERSIST_CONFIG_LOG("  r7: 0x%08X\n", cfg->r7);
    SYS_PERSIST_CONFIG_LOG("  r8: 0x%08X\n", cfg->r8);
    SYS_PERSIST_CONFIG_LOG("  r9: 0x%08X\n", cfg->r9);
    SYS_PERSIST_CONFIG_LOG("  r10: 0x%08X\n", cfg->r10);
    SYS_PERSIST_CONFIG_LOG("  r11: 0x%08X\n", cfg->r11);
    SYS_PERSIST_CONFIG_LOG("  r12: 0x%08X\n", cfg->r12);
    SYS_PERSIST_CONFIG_LOG("  r13: 0x%08X\n", cfg->r13);
    SYS_PERSIST_CONFIG_LOG("  r14: 0x%08X\n", cfg->r14);
    SYS_PERSIST_CONFIG_LOG("  r15: 0x%08X\n", cfg->r15);
    SYS_PERSIST_CONFIG_LOG("  r16: 0x%08X\n", cfg->r16);
    SYS_PERSIST_CONFIG_LOG("  r17: 0x%08X\n", cfg->r17);
    SYS_PERSIST_CONFIG_LOG("  r18: 0x%08X\n", cfg->r18);
    SYS_PERSIST_CONFIG_LOG("  r19: 0x%08X\n", cfg->r19);
    SYS_PERSIST_CONFIG_LOG("  r20: 0x%08X\n", cfg->r20);
    SYS_PERSIST_CONFIG_LOG("  r21: 0x%08X\n", cfg->r21);
    SYS_PERSIST_CONFIG_LOG("  r22: 0x%08X\n", cfg->r22);
    SYS_PERSIST_CONFIG_LOG("  r23: 0x%08X\n", cfg->r23);
    SYS_PERSIST_CONFIG_LOG("  r24: 0x%08X\n", cfg->r24);
    SYS_PERSIST_CONFIG_LOG("  r25: 0x%08X\n", cfg->r25);
    SYS_PERSIST_CONFIG_LOG("  r27: 0x%08X\n", cfg->r27);
    SYS_PERSIST_CONFIG_LOG("  r28: 0x%08X\n", cfg->r28);
    SYS_PERSIST_CONFIG_LOG("  r29: 0x%08X\n", cfg->r29);
    SYS_PERSIST_CONFIG_LOG("  r32: 0x%08X\n", cfg->r32);
    SYS_PERSIST_CONFIG_LOG("  r33: 0x%08X\n", cfg->r33);
    SYS_PERSIST_CONFIG_LOG("  r34: 0x%08X\n", cfg->r34);
    SYS_PERSIST_CONFIG_LOG("  r35: 0x%08X\n", cfg->r35);
    SYS_PERSIST_CONFIG_LOG("  r36: 0x%08X\n", cfg->r36);
    SYS_PERSIST_CONFIG_LOG("  r37: 0x%08X\n", cfg->r37);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 12);
}

/* Dump sys_persist_rc */
void sys_persist_dump_rc(void)
{
    sys_persist_rc_t *cfg = (sys_persist_rc_t *)SYS_PERSIST_CONFIG_RC_BASE;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_rc ===\n");
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", cfg->rcbeken);
    SYS_PERSIST_CONFIG_LOG("  r0: 0x%08X\n", cfg->r0);
    SYS_PERSIST_CONFIG_LOG("  r1: 0x%08X\n", cfg->r1);
    SYS_PERSIST_CONFIG_LOG("  r2: 0x%08X\n", cfg->r2);
    SYS_PERSIST_CONFIG_LOG("  r3: 0x%08X\n", cfg->r3);
    SYS_PERSIST_CONFIG_LOG("  r7: 0x%08X\n", cfg->r7);
    SYS_PERSIST_CONFIG_LOG("  r8: 0x%08X\n", cfg->r8);
    SYS_PERSIST_CONFIG_LOG("  r9: 0x%08X\n", cfg->r9);
    SYS_PERSIST_CONFIG_LOG("  r10: 0x%08X\n", cfg->r10);
    SYS_PERSIST_CONFIG_LOG("  r11: 0x%08X\n", cfg->r11);
    SYS_PERSIST_CONFIG_LOG("  r12: 0x%08X\n", cfg->r12);
    SYS_PERSIST_CONFIG_LOG("  r13: 0x%08X\n", cfg->r13);
    SYS_PERSIST_CONFIG_LOG("  r15: 0x%08X\n", cfg->r15);
    SYS_PERSIST_CONFIG_LOG("  r16: 0x%08X\n", cfg->r16);
    SYS_PERSIST_CONFIG_LOG("  r17: 0x%08X\n", cfg->r17);
    SYS_PERSIST_CONFIG_LOG("  r18: 0x%08X\n", cfg->r18);
    SYS_PERSIST_CONFIG_LOG("  r19: 0x%08X\n", cfg->r19);
    SYS_PERSIST_CONFIG_LOG("  r21: 0x%08X\n", cfg->r21);
    SYS_PERSIST_CONFIG_LOG("  r22: 0x%08X\n", cfg->r22);
    SYS_PERSIST_CONFIG_LOG("  r23: 0x%08X\n", cfg->r23);
    SYS_PERSIST_CONFIG_LOG("  r24: 0x%08X\n", cfg->r24);
    SYS_PERSIST_CONFIG_LOG("  r25: 0x%08X\n", cfg->r25);
    SYS_PERSIST_CONFIG_LOG("  r26: 0x%08X\n", cfg->r26);
    SYS_PERSIST_CONFIG_LOG("  r27: 0x%08X\n", cfg->r27);
    SYS_PERSIST_CONFIG_LOG("  r28: 0x%08X\n", cfg->r28);
    SYS_PERSIST_CONFIG_LOG("  r31: 0x%08X\n", cfg->r31);
    SYS_PERSIST_CONFIG_LOG("  r32: 0x%08X\n", cfg->r32);
    SYS_PERSIST_CONFIG_LOG("  r33: 0x%08X\n", cfg->r33);
    SYS_PERSIST_CONFIG_LOG("  r34: 0x%08X\n", cfg->r34);
    SYS_PERSIST_CONFIG_LOG("  r35: 0x%08X\n", cfg->r35);
    SYS_PERSIST_CONFIG_LOG("  r36: 0x%08X\n", cfg->r36);
    SYS_PERSIST_CONFIG_LOG("  r37: 0x%08X\n", cfg->r37);
    SYS_PERSIST_CONFIG_LOG("  r38: 0x%08X\n", cfg->r38);
    SYS_PERSIST_CONFIG_LOG("  r39: 0x%08X\n", cfg->r39);
    SYS_PERSIST_CONFIG_LOG("  r40: 0x%08X\n", cfg->r40);
    SYS_PERSIST_CONFIG_LOG("  r41: 0x%08X\n", cfg->r41);
    SYS_PERSIST_CONFIG_LOG("  r42: 0x%08X\n", cfg->r42);
    SYS_PERSIST_CONFIG_LOG("  r43: 0x%08X\n", cfg->r43);
    SYS_PERSIST_CONFIG_LOG("  r44: 0x%08X\n", cfg->r44);
    SYS_PERSIST_CONFIG_LOG("  r45: 0x%08X\n", cfg->r45);
    SYS_PERSIST_CONFIG_LOG("  r46: 0x%08X\n", cfg->r46);
    SYS_PERSIST_CONFIG_LOG("  r47: 0x%08X\n", cfg->r47);
    SYS_PERSIST_CONFIG_LOG("  r48: 0x%08X\n", cfg->r48);
    SYS_PERSIST_CONFIG_LOG("  r49: 0x%08X\n", cfg->r49);
    SYS_PERSIST_CONFIG_LOG("  r50: 0x%08X\n", cfg->r50);
    SYS_PERSIST_CONFIG_LOG("  r51: 0x%08X\n", cfg->r51);
    SYS_PERSIST_CONFIG_LOG("  r52: 0x%08X\n", cfg->r52);
    SYS_PERSIST_CONFIG_LOG("  r53: 0x%08X\n", cfg->r53);
    SYS_PERSIST_CONFIG_LOG("  r54: 0x%08X\n", cfg->r54);
    SYS_PERSIST_CONFIG_LOG("  r55: 0x%08X\n", cfg->r55);
    SYS_PERSIST_CONFIG_LOG("  r56: 0x%08X\n", cfg->r56);
    SYS_PERSIST_CONFIG_LOG("  r57: 0x%08X\n", cfg->r57);
    SYS_PERSIST_CONFIG_LOG("  r58: 0x%08X\n", cfg->r58);
    SYS_PERSIST_CONFIG_LOG("  r59: 0x%08X\n", cfg->r59);
    SYS_PERSIST_CONFIG_LOG("  r61: 0x%08X\n", cfg->r61);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 32);
}

/* Dump sys_persist_pm */
void sys_persist_dump_pm(void)
{
    sys_persist_pm_t *cfg = (sys_persist_pm_t *)SYS_PERSIST_CONFIG_PM_BASE;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_pm ===\n");
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", cfg->pm);
    SYS_PERSIST_CONFIG_LOG("  wifipll_vanaldosel: 0x%02X\n", cfg->wifipll_vanaldosel);
    SYS_PERSIST_CONFIG_LOG("  wifipll_hpssren: 0x%02X\n", cfg->wifipll_hpssren);
    SYS_PERSIST_CONFIG_LOG("  wifipll_anabufsel_tx1: 0x%02X\n", cfg->wifipll_anabufsel_tx1);
    SYS_PERSIST_CONFIG_LOG("  wifipll_anabufsel_tx0: 0x%02X\n", cfg->wifipll_anabufsel_tx0);
    SYS_PERSIST_CONFIG_LOG("  wifipll_anabufsel_rx1: 0x%02X\n", cfg->wifipll_anabufsel_rx1);
    SYS_PERSIST_CONFIG_LOG("  wifipll_anabufsel_rx0: 0x%02X\n", cfg->wifipll_anabufsel_rx0);
    SYS_PERSIST_CONFIG_LOG("  btpll_vanaldosel_high: 0x%02X\n", cfg->btpll_vanaldosel_high);
    SYS_PERSIST_CONFIG_LOG("  btpll_vanaldosel_mid: 0x%02X\n", cfg->btpll_vanaldosel_mid);
    SYS_PERSIST_CONFIG_LOG("  btpll_vanaldosel_low: 0x%02X\n", cfg->btpll_vanaldosel_low);
    SYS_PERSIST_CONFIG_LOG("  btpll_hpssren: 0x%02X\n", cfg->btpll_hpssren);
    SYS_PERSIST_CONFIG_LOG("  btpll_anabufsel_tx1: 0x%02X\n", cfg->btpll_anabufsel_tx1);
    SYS_PERSIST_CONFIG_LOG("  btpll_anabufsel_tx0: 0x%02X\n", cfg->btpll_anabufsel_tx0);
    SYS_PERSIST_CONFIG_LOG("  btpll_anabufsel_rx1: 0x%02X\n", cfg->btpll_anabufsel_rx1);
    SYS_PERSIST_CONFIG_LOG("  btpll_anabufsel_rx0: 0x%02X\n", cfg->btpll_anabufsel_rx0);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_vanaldosel: 0x%02X\n", cfg->lvsleep_vanaldosel);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_dldohp_high_temp: 0x%02X\n", cfg->lvsleep_dldohp_high_temp);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_aldohp_high_temp: 0x%02X\n", cfg->lvsleep_aldohp_high_temp);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_dldohp_low_temp: 0x%02X\n", cfg->lvsleep_dldohp_low_temp);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_aldohp_low_temp: 0x%02X\n", cfg->lvsleep_aldohp_low_temp);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_bypassen: 0x%02X\n", cfg->lvsleep_bypassen);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_ioldolp: 0x%02X\n", cfg->lvsleep_ioldolp);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_iburstsel: 0x%02X\n", cfg->lvsleep_iburstsel);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_mrosci_cal: 0x%02X\n", cfg->lvsleep_mrosci_cal);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_avea_sel: 0x%02X\n", cfg->lvsleep_avea_sel);
    SYS_PERSIST_CONFIG_LOG("  lvsleep_vcorehsel: 0x%02X\n", cfg->lvsleep_vcorehsel);
    SYS_PERSIST_CONFIG_LOG("  vcorelsel: 0x%02X\n", cfg->vcorelsel);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 94);
}

/* Dump sys_persist_rf_config */
void sys_persist_dump_rf_config(void)
{
    sys_persist_rf_config_t *cfg = (sys_persist_rf_config_t *)SYS_PERSIST_CONFIG_RF_CONFIG;
    if (!cfg) return;
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_rf_config ===\n");
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", cfg->rf_cfg);
    SYS_PERSIST_CONFIG_LOG("  pwr_gain_base_11b: 0x%08X\n", cfg->pwr_gain_base_11b);
    SYS_PERSIST_CONFIG_LOG("  pwr_gain_base_11g: 0x%08X\n", cfg->pwr_gain_base_11g);
    SYS_PERSIST_CONFIG_LOG("  pwr_gain_base_11a: 0x%08X\n", cfg->pwr_gain_base_11a);
    SYS_PERSIST_CONFIG_LOG("  pwr_gain_base_ble: 0x%08X\n", cfg->pwr_gain_base_ble);
    SYS_PERSIST_CONFIG_LOG("  pwr_gain_base_thread: 0x%08X\n", cfg->pwr_gain_base_thread);
    SYS_PERSIST_CONFIG_LOG("  pwr_shift_in_srrc: 0x%04X\n", cfg->pwr_shift_in_srrc);
    SYS_PERSIST_CONFIG_LOG("  test_mode_temp_optimize: 0x%02X\n", cfg->test_mode_temp_optimize);
    SYS_PERSIST_CONFIG_LOG("  test_mode_fir_11b: 0x%02X\n", cfg->test_mode_fir_11b);
    SYS_PERSIST_CONFIG_LOG("  test_mode_fir_11g: 0x%02X\n", cfg->test_mode_fir_11g);
    SYS_PERSIST_CONFIG_LOG("  test_mode_fir_11n: 0x%02X\n", cfg->test_mode_fir_11n);
    SYS_PERSIST_CONFIG_LOG("  test_mode_shift_11b: 0x%02X\n", cfg->test_mode_shift_11b);
    SYS_PERSIST_CONFIG_LOG("  test_mode_shift_11g: 0x%02X\n", cfg->test_mode_shift_11g);
    SYS_PERSIST_CONFIG_LOG("  test_mode_shift_11n: 0x%02X\n", cfg->test_mode_shift_11n);
    SYS_PERSIST_CONFIG_LOG("  ftpwr_cali_valid: 0x%02X\n", cfg->ftpwr_cali_valid);
    SYS_PERSIST_CONFIG_LOG("  cali_per_temp_bias: 0x%02X\n", cfg->cali_per_temp_bias);
    SYS_PERSIST_CONFIG_LOG("  cali_per_temp_rxadc: 0x%02X\n", cfg->cali_per_temp_rxadc);
    SYS_PERSIST_CONFIG_LOG("  reserved: [array, size=%d]\n", 88);
}

/* Dump TLV */
void sys_persist_dump_tlv(void)
{
    sys_persist_tlv_t *tlv = (sys_persist_tlv_t *)SYS_PERSIST_CONFIG_TLV_BASE;
    if (!tlv) return;
    
    SYS_PERSIST_CONFIG_LOG("=== sys_persist_tlv ===\n");
    
    /* Read name from offset 0 (relative to tlv_base) */
    char name[8] = {0};
    memcpy(name, (uint8_t *)tlv + 0, 8);
    SYS_PERSIST_CONFIG_LOG("  name: %s\n", name);
    
    /* Traverse all TLV entries starting from offset 8 (relative to tlv_base) */
    uint8_t *p = (uint8_t *)tlv + 8;
    
    /* Traverse all TLV entries until end of config */
    uint16_t i = 0;
    /* tlv_base is at offset 800, calculate remaining space */
    uint8_t *config_base = (uint8_t *)SYS_PERSIST_CONFIG_FLASH_OFFSET;
    uint8_t *end = config_base + CONFIG_SYS_PERSIST_SIZE;
    while (p < end) {
        /* Check if there's enough space for a TLV entry (at least type + length) */
        if (p + sizeof(uint16_t) * 2 > end) break;
        
        sys_persist_tlv_t *entry = (sys_persist_tlv_t *)p;
        
        /* Check if entry is valid (type and length not both zero) */
        if (entry->type == 0 && entry->length == 0) break;
        
        /* Check if entry length is valid */
        if (p + sizeof(uint16_t) * 2 + entry->length > end) break;
        
        uint16_t type_with_flag = entry->type;
        uint16_t type_base = type_with_flag & 0x7FFF; /* Clear bit15 */
        SYS_PERSIST_CONFIG_LOG("  TLV[%u]: type=0x%04X (base=0x%04X), length=%u\n", i, type_with_flag, type_base, entry->length);
        
        /* Check bit15 to determine if it's a reg_mask_value_tlv */
        if (type_with_flag & 0x8000) {
            /* reg_mask_value_tlv type */
            reg_mask_value_tlv_t *rmv_tlv = (reg_mask_value_tlv_t *)entry;
            if (entry->length >= sizeof(reg_mask_value_t)) {
                uint16_t count = entry->length / sizeof(reg_mask_value_t);
                SYS_PERSIST_CONFIG_LOG("    reg_mask_value count: %u\n", count);
                for (uint16_t j = 0; j < count; j++) {
                    SYS_PERSIST_CONFIG_LOG("      [%u] reg=0x%08X, mask=0x%08X, value=0x%08X\n",
                        j, rmv_tlv->rmv[j].reg, rmv_tlv->rmv[j].mask, rmv_tlv->rmv[j].value);
                }
            } else {
                SYS_PERSIST_CONFIG_LOG("    Warning: length %u < sizeof(reg_mask_value_t)\n", entry->length);
            }
        } else {
            /* Normal TLV type, print raw data */
            SYS_PERSIST_CONFIG_LOG("    data: ");
            for (uint16_t j = 0; j < entry->length && j < 16; j++) {
                SYS_PERSIST_CONFIG_LOG("%02X ", entry->data[j]);
            }
            if (entry->length > 16) {
                SYS_PERSIST_CONFIG_LOG("...");
            }
            SYS_PERSIST_CONFIG_LOG("\n");
        }
        
        p += sizeof(uint16_t) * 2 + entry->length; /* type + length + data */
        i++;
    }
}

#endif /* CONFIG_PERSIST_CONFIG_CLI */


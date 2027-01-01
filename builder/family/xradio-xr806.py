from os.path import join
from shutil import copyfile

from platformio.platform.board import PlatformBoardConfig
from SCons.Script import DefaultEnvironment, Environment

env: Environment = DefaultEnvironment()
board: PlatformBoardConfig = env.BoardConfig()
queue = env.AddLibraryQueue("xradio-xr806")
env.ConfigureFamily()

# Load prj_config.h into env
env.LoadConfig(join("$FAMILY_DIR", "base", "config", "prj_config.h"))

CPU = [
    "-mcpu=cortex-m33",
    "-march=armv8-m.main+dsp",
    "-mfpu=fpv5-sp-d16",
    "-mfloat-abi=softfp",
    "-mcmse",
    "-mthumb",
]

# Power design of the board: "ldo" (e.g. WXU) or "dcdc" (an inductor at VDD_LX).
# The SDK and the bootloader stop at boot if this does not match the hardware.
power = board.get("build.xr806_power", "ldo")
if power not in ("ldo", "dcdc"):
    raise ValueError(f"Unknown XR806 power design '{power}', expected 'ldo' or 'dcdc'")
boot_bin = "boot_40M.bin"
if power == "dcdc":
    queue.AppendPublic(CPPDEFINES=[("CONFIG_PWR_INTERNAL_DCDC", "1")])
    boot_bin = "boot_40M_dcdc.bin"

# Flags
queue.AppendPublic(
    CCFLAGS=[
        *CPU,
        "-fno-common",
    ],
    CPPDEFINES=[
        # chip.mk
        ("CONFIG_CHIP_ARCH_VER", "3"),
        "CONFIG_ARCH_APP_CORE",
        "CONFIG_CPU_CM33F",
        ("PLATFORM_XR806", "1"),
        # config.mk
        ("CONFIG_RAM_START", "0x00201000"),
        ("CONFIG_PSRAM_START", "0x01400000"),
        ("MBEDTLS_CONFIG_FILE", r"\"mbedtls_config.h\""),
    ],
    CPPPATH=[
        # SDK public headers
        join("$SDK_DIR", "include"),
        join("$SDK_DIR", "include", "driver", "cmsis"),
        join("$SDK_DIR", "include", "net"),
        join("$SDK_DIR", "include", "net", "mbedtls-2.16.0"),
        join("$SDK_DIR", "include", "net", "mbedtls-2.16.0", "mbedtls", "configs"),
        join("$SDK_DIR", "include", "kernel", "FreeRTOS", "FreeRTOSv10.2.1"),
        join(
            "$SDK_DIR",
            "include",
            "kernel",
            "FreeRTOS",
            "FreeRTOSv10.2.1",
            "portable",
            "GCC",
            "ARM_CM33_NTZ",
        ),
        join(
            "$SDK_DIR",
            "include",
            "kernel",
            "FreeRTOS",
            "FreeRTOSv10.2.1",
            "portable",
            "GCC",
            "ARM_CM33_NTZ",
            "non_secure",
        ),
        join("$SDK_DIR", "project"),
    ],
    ASFLAGS=[
        *CPU,
        "-x",
        "assembler-with-cpp",
        "-c",
        # gcc.mk AS_SYMBOLS
        "-DCONFIG_CHIP_ARCH_VER=3",
        "-DCONFIG_CPU_CM33F",
        "-include",
        join("$SDK_DIR", "include", "generated", "autoconf.h"),
    ],
    LINKFLAGS=[
        *CPU,
        "--specs=nano.specs",
        # startup.s calls _start (base/port/xr806_main.c) instead of the C library's crt0
        "-nostartfiles",
        "-Wl,-wrap,exit",
        "-Wl,-wrap,gettimeofday",
        "-Wl,-wrap,settimeofday",
        "-Wl,-wrap,time",
        "-Wl,-wrap,memcpy",
        "-Wl,-wrap,memset",
        "-Wl,-wrap,memmove",
        # the "chip", "xrsys" and "rom" libraries override weak symbols of each other;
        # "xrc" has the heap wrappers that the ROM calls (wrap_malloc.c)
        "-Wl,--whole-archive",
        "-lchip",
        "-lxrsys",
        "-lrom",
        "-lxrc",
        "-Wl,--no-whole-archive",
    ],
)
queue.AppendPrivate(
    CCFLAGS=[
        # only the SDK uses include/libc, which redefines int32_t as int
        "-I" + join("$SDK_DIR", "include", "libc"),
        "-include",
        "sys/types.h",
        "-include",
        "xr_config.h",
        "-Wno-cpp",
        "-Wno-pointer-arith",
        "-Wno-unused-function",
        "-Wno-unused-variable",
        "-Wno-unused-but-set-variable",
        "-Wno-format-truncation",
    ],
    CPPDEFINES=[
        # base/config/prj_config.h
        ("FLASH_SYSINFO_OFFSET", "${FLASH_SYSINFO_OFFSET}"),
    ],
    CFLAGS=[
        "-Wno-implicit-function-declaration",
        "-Wno-incompatible-pointer-types",
        "-Wno-int-conversion",
        "-Wno-discarded-qualifiers",
    ],
)

# Sources - SDK drivers and system
queue.AddLibrary(
    name="chip",
    base_dir=join("$SDK_DIR", "src", "driver", "chip"),
    srcs=[
        "+<*.c>",
        "+<*/*.c>",
        "-<psram/*.c>",
        "-<sdmmc/*.c>",
    ],
)
queue.AddLibrary(
    name="xrsys",
    base_dir=join("$SDK_DIR", "src", "sys"),
    srcs=[
        "+<**/*.c>",
        "+<**/*.s>",
    ],
)
queue.AddLibrary(
    name="rom",
    base_dir=join("$SDK_DIR", "src", "rom"),
    srcs=[
        "+<rom_core.c>",
    ],
)
queue.AddLibrary(
    name="xrc",
    base_dir=join("$SDK_DIR", "src", "libc"),
    srcs=[
        # stdio goes to the LibreTiny printf library instead of wrap_stdio.c
        "+<wrap_malloc.c>",
        "+<wrap_time.c>",
    ],
)
queue.AddLibrary(
    name="os",
    base_dir=join("$SDK_DIR", "src", "kernel"),
    srcs=[
        # the FreeRTOS kernel is in ROM; only the patched files are built
        "+<FreeRTOS/FreeRTOSv10.2.1/Patch/*.c>",
        "+<os/FreeRTOS/*.c>",
    ],
)
for name in ["image", "pm", "efpg", "sdd", "util", "debug"]:
    queue.AddLibrary(
        name=name,
        base_dir=join("$SDK_DIR", "src", name),
        srcs=[
            "+<*.c>",
            "+<*.s>",
        ],
    )
queue.AddLibrary(
    name="ota",
    base_dir=join("$SDK_DIR", "src", "ota"),
    srcs=[
        "+<*.c>",
        "-<ota_http.c>",
    ],
)
queue.AddLibrary(
    name="mbuf",
    base_dir=join("$SDK_DIR", "src", "wlan"),
    srcs=[
        "+<*.c>",
        "+<mbuf/*.c>",
    ],
)

# Sources - project framework (startup, board, platform and network init)
queue.AddLibrary(
    name="xr806_project",
    base_dir=join("$SDK_DIR", "project", "common"),
    srcs=[
        "+<startup/gcc/*.c>",
        "+<startup/gcc/*.s>",
        "+<board/board.c>",
        "+<board/board_common.c>",
        "+<board/xr806_wxu/*.c>",
        "+<framework/platform_init.c>",
        "+<framework/net_ctrl.c>",
        "+<framework/net_sys.c>",
        "+<framework/sysinfo.c>",
        "+<framework/sys_monitor.c>",
        "+<framework/sys_ctrl/*.c>",
    ],
    includes=[
        "+<.>",
        "+<board/xr806_wxu>",
        "+<framework>",
    ],
    options=dict(
        # project/project.mk
        CCFLAGS=["-include", "common/prj_conf_opt.h"],
    ),
)

# Sources - DHCP server for the access point
queue.AddLibrary(
    name="udhcpd",
    base_dir=join("$SDK_DIR", "src", "net", "udhcp-0.9.8"),
    srcs=[
        "+<usr_dhcpd.c>",
        "+<arpping.c>",
        "+<files.c>",
        "+<leases.c>",
        "+<serverpacket.c>",
        "+<options.c>",
        "+<socket.c>",
        "+<packet.c>",
        "+<dhcp_time.c>",
        "+<dns_server.c>",
    ],
    options=dict(
        CPPDEFINES=[
            ("VERSION", r"\"0.9.8\""),
            "XR_DHCPD",
            "DHCPD_LWIP",
            "DHCPD_HEAP_REPLACE_STACK",
            "DHCPD_USRCFG",
            "DHCPD_FREERTOS",
            "DHCPD_ICMPPING",
            "DHCPD_LOW_LEVEL",
            "DHCPD_USE_DEFAULT_INIT",
            "DHCPD_UPGRADE_STA_MAC",
            "DHCPD_TIMEALT",
        ],
    ),
)

# Sources - lwIP
queue.AddExternalLibrary("lwip", port="xr806")

# Sources - mbedTLS
queue.AddLibrary(
    name="mbedtls",
    base_dir=join("$SDK_DIR", "src", "net", "mbedtls-2.16.0"),
    srcs=[
        "+<library/*.c>",
    ],
)

# Libs & linker config
queue.AppendPublic(
    LIBPATH=[
        join("$SDK_DIR", "lib"),
        join("$SDK_DIR", "lib", "xradio_v3"),
    ],
    LIBS=[
        "wlan",
        "wpas_hostapd",
        "net80211",
        "xrwireless",
        "net80211",
        "m",
        "c",
        "nosys",
        "gcc",
    ],
)

# PHY_RF_DPD_RecipFunc() of the PHY library loops forever for an input of 0;
# base/fixups/phy_rf_dpd.c replaces it in a copy where the symbol is weak
phy_lib = env.Command(
    join("$BUILD_DIR", "libxrwireless_phy_fixed.a"),
    join("$SDK_DIR", "lib", "xradio_v3", "libxrwireless_phy.a"),
    "$OBJCOPY --weaken-symbol=PHY_RF_DPD_RecipFunc $SOURCE $TARGET",
)
queue.AppendPublic(
    LIBS=[phy_lib],
    LINKFLAGS=["-Wl,-u,PHY_RF_DPD_RecipFunc"],
)

# Keepalive in the WLAN firmware (board_build.xr806_wlan_keepalive = yes): the WLAN core keeps a TCP connection
# alive while the CPU sleeps (xr806_wlan_keepalive.h). The flash image keeps the stock wlan_fw.bin; the changed copy
# is built here from it, linked into XIP flash and served to the WLAN driver by the image_rw() wrapper.
# With board_build.xr806_wlan_fw_at_boot = yes the driver gets the changed firmware already at boot.
if board.get("build.xr806_wlan_keepalive", "no") == "yes":
    import sys

    sys.path.insert(0, join(env.PioPlatform().get_dir(), "tools"))
    import xr806_wlan_fw

    toolchain_bin = join(
        env.PioPlatform().get_package_dir("toolchain-gccarmnoneeabi"), "bin"
    )

    def build_wlan_fw(target, source, env):
        from pathlib import Path

        xr806_wlan_fw.write_firmware(
            Path(str(source[0])), Path(str(target[0])), Path(toolchain_bin)
        )

    wlan_fw = env.Command(
        join("$BUILD_DIR", "wlan_fw_keepalive.bin"),
        [
            join("$SDK_DIR", "bin", "xradio_v3", "wlan_fw.bin"),
            *env.Glob(join(env.PioPlatform().get_dir(), "tools", "xr806_wlan_fw", "*")),
        ],
        env.VerboseAction(
            build_wlan_fw, "Building WLAN firmware with the keepalive module"
        ),
    )

    def write_blob_source(target, source, env):
        # The firmware as read-only data in XIP flash
        with open(str(target[0]), "w") as f:
            f.write(
                '    .section .xip_rodata.xr806_wlan_fw_keepalive, "a", %progbits\n'
                "    .balign 4\n"
                "    .global xr806_wlan_fw_keepalive\n"
                "xr806_wlan_fw_keepalive:\n"
                f'    .incbin "{source[0]}"\n'
                "    .global xr806_wlan_fw_keepalive_end\n"
                "xr806_wlan_fw_keepalive_end:\n"
            )

    blob_src = env.Command(
        join("$BUILD_DIR", "wlan_fw_keepalive_blob.S"),
        wlan_fw,
        env.VerboseAction(write_blob_source, "Generating $TARGET"),
    )
    blob_obj = env.Command(
        join("$BUILD_DIR", "wlan_fw_keepalive_blob.o"),
        [blob_src, wlan_fw],
        "$CC -mcpu=cortex-m33 -mthumb -c ${SOURCES[0]} -o $TARGET",
    )
    blob_lib = env.Command(
        join("$BUILD_DIR", "libwlan_fw_keepalive.a"),
        blob_obj,
        "$AR rcs $TARGET $SOURCE",
    )
    queue.AppendPublic(
        CPPDEFINES=[("LT_XR806_WLAN_KEEPALIVE", "1")],
        LIBS=[blob_lib],
        LINKFLAGS=[
            # the keepalive captures the frames an application writes, and serves the changed firmware
            "-Wl,-wrap,lwip_write",
            "-Wl,-wrap,lwip_writev",
            "-Wl,-wrap,image_rw",
        ],
    )
    if board.get("build.xr806_wlan_fw_at_boot", "no") == "yes":
        queue.AppendPublic(CPPDEFINES=[("LT_XR806_WLAN_FW_AT_BOOT", "1")])

# Build all libraries
queue.BuildLibraries()

# Copy the SDK image parts for ltchiptool (bootloader, WLAN firmware, radio config)
for src, dst in [
    (join("bin", "xradio_v3", "boot", "xr806", boot_bin), "boot.bin"),
    (join("bin", "xradio_v3", "wlan_bl.bin"), "wlan_bl.bin"),
    (join("bin", "xradio_v3", "wlan_fw.bin"), "wlan_fw.bin"),
    (join("bin", "xradio_v3", "sys_sdd_40M.bin"), "sys_sdd.bin"),
]:
    copyfile(join(env.subst("$SDK_DIR"), src), join(env.subst("$BUILD_DIR"), dst))

# Main firmware outputs and actions
image_ota = "${BUILD_DIR}/image_ota.${FLASH_DOWNLOAD_OFFSET}.bin"
image_boot = "${BUILD_DIR}/image_boot.${FLASH_BOOT_OFFSET}.bin"
image_app = "${BUILD_DIR}/image_app.${FLASH_APP_OFFSET}.bin"
# Empty OTA config (FDCM): a wired flash then boots the new app, whatever the previous
# firmware (e.g. the vendor's) left in this sector, and OTA updates can follow
image_ota_cfg = env.subst("${BUILD_DIR}/image_ota_cfg.${FLASH_OTA_CFG_OFFSET}.bin")
with open(image_ota_cfg, "wb") as f:
    f.write(b"\xff" * int(env.subst("${FLASH_OTA_CFG_LENGTH}"), 0))
env.Replace(
    # linker command
    LINK='${LTCHIPTOOL} link2bin ${BOARD_JSON} "" ""',
    # UF2OTA input list
    UF2OTA=[
        # XZ-compressed app for the download partition; the bootloader unpacks it
        f"{image_ota}=device:download",
        # binary images for flasher
        f"{image_boot}=flasher:boot",
        f"{image_app}=flasher:app",
        f"{image_ota_cfg}=flasher:ota_cfg",
    ],
)

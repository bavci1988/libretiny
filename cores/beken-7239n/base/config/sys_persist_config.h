#ifndef SYS_PERSIST_CONFIG_H
#define SYS_PERSIST_CONFIG_H

#define CONFIG_SYS_PERSIST_SIZE 0x1000
#define CONFIG_SYS_PERSIST_ALIGNED_SIZE 0x370

/* C代码部分，仅在非链接器脚本环境中包含 */
#ifndef __ASSEMBLER__
#include <stdint.h>
#include "partitions.h"

#ifndef SYS_PERSIST_CONFIG_FLASH_OFFSET
#define SYS_PERSIST_CONFIG_FLASH_OFFSET (CONFIG_PRIMARY_CPU0_APP_VIRTUAL_CODE_START + 0x02000000)
#endif

/* 数据结构定义 */
typedef struct reg_mask_value {
    uint32_t reg;
    uint32_t mask;
    uint32_t value;
} reg_mask_value_t;

typedef struct reg_mask_value_tlv {
    uint16_t type;
    uint16_t length;
    reg_mask_value_t rmv[0];
} reg_mask_value_tlv_t;

typedef struct sys_persist_tlv {
    uint16_t type;
    uint16_t length;
    uint8_t data[0];
} sys_persist_tlv_t;

#define SYS_PERSIST_CONFIG_HDR_BASE (0 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for hdr_base */
typedef struct sys_persist_hdr {
    uint32_t magic;
    uint32_t crc32;
    uint32_t version;
    uint32_t date;
    uint8_t reserved[16];
} sys_persist_hdr_t;

#define SYS_PERSIST_CONFIG_SYS_BASE (32 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for sys_base */
typedef struct sys_persist_sys {
    char sys[8];
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t r13;
    uint32_t r14;
    uint32_t r15;
    uint8_t reserved[24];
} sys_persist_sys_t;

#define SYS_PERSIST_CONFIG_TRX_BASE (128 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for trx_base */
typedef struct sys_persist_trx {
    char trx[8];
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t r13;
    uint32_t r14;
    uint32_t r15;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    uint32_t r21;
    uint32_t r22;
    uint32_t r23;
    uint32_t r24;
    uint32_t r25;
    uint32_t r27;
    uint32_t r28;
    uint32_t r29;
    uint32_t r32;
    uint32_t r33;
    uint32_t r34;
    uint32_t r35;
    uint32_t r36;
    uint32_t r37;
    uint8_t reserved[12];
} sys_persist_trx_t;

#define SYS_PERSIST_CONFIG_RC_BASE (288 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for rc_base */
typedef struct sys_persist_rc {
    char rcbeken[8];
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t r13;
    uint32_t r15;
    uint32_t r16;
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r21;
    uint32_t r22;
    uint32_t r23;
    uint32_t r24;
    uint32_t r25;
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    uint32_t r31;
    uint32_t r32;
    uint32_t r33;
    uint32_t r34;
    uint32_t r35;
    uint32_t r36;
    uint32_t r37;
    uint32_t r38;
    uint32_t r39;
    uint32_t r40;
    uint32_t r41;
    uint32_t r42;
    uint32_t r43;
    uint32_t r44;
    uint32_t r45;
    uint32_t r46;
    uint32_t r47;
    uint32_t r48;
    uint32_t r49;
    uint32_t r50;
    uint32_t r51;
    uint32_t r52;
    uint32_t r53;
    uint32_t r54;
    uint32_t r55;
    uint32_t r56;
    uint32_t r57;
    uint32_t r58;
    uint32_t r59;
    uint32_t r61;
    uint8_t reserved[32];
} sys_persist_rc_t;

#define SYS_PERSIST_CONFIG_PM_BASE (544 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for pm_base */
typedef struct sys_persist_pm {
    char pm[8];
    uint8_t wifipll_vanaldosel;
    uint8_t wifipll_hpssren;
    uint8_t wifipll_anabufsel_tx1;
    uint8_t wifipll_anabufsel_tx0;
    uint8_t wifipll_anabufsel_rx1;
    uint8_t wifipll_anabufsel_rx0;
    uint8_t btpll_vanaldosel_high;
    uint8_t btpll_vanaldosel_mid;
    uint8_t btpll_vanaldosel_low;
    uint8_t btpll_hpssren;
    uint8_t btpll_anabufsel_tx1;
    uint8_t btpll_anabufsel_tx0;
    uint8_t btpll_anabufsel_rx1;
    uint8_t btpll_anabufsel_rx0;
    uint8_t lvsleep_vanaldosel;
    uint8_t lvsleep_dldohp_high_temp;
    uint8_t lvsleep_aldohp_high_temp;
    uint8_t lvsleep_dldohp_low_temp;
    uint8_t lvsleep_aldohp_low_temp;
    uint8_t lvsleep_bypassen;
    uint8_t lvsleep_ioldolp;
    uint8_t lvsleep_iburstsel;
    uint8_t lvsleep_mrosci_cal;
    uint8_t lvsleep_avea_sel;
    uint8_t lvsleep_vcorehsel;
    uint8_t vcorelsel;
    uint8_t reserved[94];
} sys_persist_pm_t;

#define SYS_PERSIST_CONFIG_RF_CONFIG (672 + SYS_PERSIST_CONFIG_FLASH_OFFSET)

/* Structure for rf_config */
typedef struct sys_persist_rf_config {
    char rf_cfg[8];
    uint32_t pwr_gain_base_11b;
    uint32_t pwr_gain_base_11g;
    uint32_t pwr_gain_base_11a;
    uint32_t pwr_gain_base_ble;
    uint32_t pwr_gain_base_thread;
    uint16_t pwr_shift_in_srrc;
    uint8_t test_mode_temp_optimize;
    uint8_t test_mode_fir_11b;
    uint8_t test_mode_fir_11g;
    uint8_t test_mode_fir_11n;
    uint8_t test_mode_shift_11b;
    uint8_t test_mode_shift_11g;
    uint8_t test_mode_shift_11n;
    uint8_t ftpwr_cali_valid;
    uint8_t cali_per_temp_bias;
    uint8_t cali_per_temp_rxadc;
    uint8_t reserved[88];
} sys_persist_rf_config_t;

#define SYS_PERSIST_CONFIG_TLV_BASE (800 + SYS_PERSIST_CONFIG_FLASH_OFFSET)
#define SYS_PERSIST_CONFIG_TLV_TLV_TEST1 0x0000
#define SYS_PERSIST_CONFIG_TLV_TLV_TEST2 0x8001
#define SYS_PERSIST_CONFIG_TLV_TLV_TEST3 0x8002
sys_persist_hdr_t *get_sys_persist_hdr(void);
sys_persist_sys_t *get_sys_persist_sys(void);
sys_persist_trx_t *get_sys_persist_trx(void);
sys_persist_rc_t *get_sys_persist_rc(void);
sys_persist_pm_t *get_sys_persist_pm(void);
sys_persist_rf_config_t *get_sys_persist_rf_config(void);

/* API声明 */
sys_persist_tlv_t *sys_persist_get_tlv(uint16_t type);
reg_mask_value_tlv_t *sys_persist_get_reg_mask_value_tlv(uint16_t type);
int sys_persist_check_crc(void);
void sys_persist_dump_hdr(void);
void sys_persist_dump_sys(void);
void sys_persist_dump_trx(void);
void sys_persist_dump_rc(void);
void sys_persist_dump_pm(void);
void sys_persist_dump_rf_config(void);
void sys_persist_dump_tlv(void);

#endif /* !__ASSEMBLER__ */

#endif /* SYS_PERSIST_CONFIG_H */

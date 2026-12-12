#ifndef SBL_CONFIG_H
#define SBL_CONFIG_H

/* bootloader has two regions: data region and paramapter region */
#define BL_START            (0)
#define BL_SIZE             (31*1024)//(60*1024)
#define BL_DATA_START       (BL_START + BL_SIZE)
#define BL_DATA_SIZE        (1*1024)//(4*1024)
#define BL_DATA_MARKER      (0x0FFEB6A7)

/* golden image region */
#define GOLDEN_REGION_START      (32*1024)  // 0x08000  48

#ifndef DUAL_SECOND_BOOTLOADER
#define GOLDEN_REGION_LEN        (96*1024) // 0x0C000 ~ 0x1D000 (len 0x11000) LPC55s14 80
#else

#define GOLDEN_REGION_LEN        (98*1024)  // 0x0C000 ~ 0x247FF

/* back up image region */
#define BACKUP_REGION_START     (146*1024)  // 0x24800
#define BACKUP_REGION_LEN       (98*1024)   // 0x24800 ~ 0x3CFFF

#define CODE_FLASH_START_NS         (BACKUP_REGION_START)  
#define CODE_FLASH_SIZE_NS           (BACKUP_REGION_LEN)

#endif

#define SBL_RAM_START       (0x20000000)
#define SBL_RAM_LEN         (64*1024)

#endif

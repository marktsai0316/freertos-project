#ifndef FREERTOS_FAT_CONFIG_H
#define FREERTOS_FAT_CONFIG_H

#define ffconfigBYTE_ORDER                  pdFREERTOS_LITTLE_ENDIAN

#define ffconfigHAS_CWD                     0
#define ffconfigLFN_SUPPORT                 1
#define ffconfigINCLUDE_SHORT_NAME          1

#define ffconfigFAT12_SUPPORT               1
#define ffconfigFAT16_SUPPORT               1

#define ffconfigTIME_SUPPORT                0
#define ffconfigREMOVABLE_MEDIA             0

#define ffconfigHASH_CACHE                  0
#define ffconfigWRITE_BOTH_FATS              1
#define ffconfigWRITE_THROUGH_CACHE          0

#define ffconfigMAX_PARTITIONS              1
#define ffconfigMAX_FILE_SYS                2

#define ffconfigMAX_FILENAME                129
#define ffconfigMAX_PATH                    260

#define ffconfigDEV_SUPPORT                 0
#define ffconfigMKDIR_RECURSIVE              0

#define ffconfigDEBUG                       0
#define ffconfigPRINTF(X)                   do {} while (0)
//add mark: 
#define ffconfigCWD_THREAD_LOCAL_INDEX    0
//#define ffconfigERRNO_THREAD_LOCAL_INDEX  1

#endif
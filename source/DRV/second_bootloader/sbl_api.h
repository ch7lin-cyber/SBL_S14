#ifndef _SBL_API_H
#define _SBL_API_H

#include <stdint.h>


typedef struct
{
    uint32_t update_flag;
    uint32_t marker;
    uint32_t update_retry_cnt;  /* max retry count after app call set_update_flag */
}sbl_nvm_t;

typedef struct
{
    void (*reinvoke)(void);
    void (*set_update_flag)(void);
    void (*test)(void);
}sbl_api_t;

int sbl_nvm_init(sbl_nvm_t* ctx);
int sbl_nvm_write(sbl_nvm_t* ctx);

extern int sbl_nvm_init(sbl_nvm_t* ctx);
extern int sbl_nvm_write(sbl_nvm_t* ctx);

#endif

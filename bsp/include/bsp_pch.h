#ifndef BSP_PCH_H
#define BSP_PCH_H

#include <stdint.h>

typedef enum
{
    PCH_G3 = 0,
    PCH_S5,
    PCH_S4,
    PCH_S3,
    PCH_S0

} pch_state_t;

/* Simulator-defined VW bits */

#define VW_SLP_S3   (1U << 0)
#define VW_SLP_S4   (1U << 1)
#define VW_SLP_S5   (1U << 2)
#define VW_PLTRST   (1U << 3)

void bsp_pch_init(void);

pch_state_t bsp_pch_get_state(void);

uint8_t bsp_pch_get_vwire(void);

int bsp_pch_set_state(pch_state_t state);

int bsp_pch_post_code(uint8_t code);

#endif
/* EVE_Platform_Zephyr.h */

#ifndef EVE_PLATFORM_ZEPHYR_H
#define EVE_PLATFORM_ZEPHYR_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>

/* Identify this platform for EVE_Platform.h selection */
#define PLATFORM_ZEPHYR 1

/* Do NOT define ESD_FUNCTION/ESD_* here.  Esd_Base.h owns those. */

/* If you want printf-style logging, don’t invent macros named ESD_* */
#ifdef CONFIG_PRINTK
  #define EVE_DEBUG_PRINTF printk
#else
  #define EVE_DEBUG_PRINTF(...) do {} while (0)
#endif

/* Keep small, safe, non-conflicting config only */
//#define EVE_CMD_FIFO_SIZE   (4 * 1024)
#define EVE_RAM_G_SIZE      (1024 * 1024)   /* BT817 GRAM size */

#endif /* EVE_PLATFORM_ZEPHYR_H */
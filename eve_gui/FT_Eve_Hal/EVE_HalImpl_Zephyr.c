/*
 * EVE_HalImpl_Zephyr.c – Zephyr backend for Bridgetek EVE HAL
 * Matches prototypes in EVE_HalImpl.h
 * 
 * NOTE: SPI code temporarily disabled for testing without display hardware
 * All functions return dummy values to allow build/test without hardware
 */

#include "EVE_HalImpl.h"
#include "EVE_Platform.h"

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* ===== Static Zephyr state ===== */

#ifdef CONFIG_EVE_CS_GPIO
static struct gpio_dt_spec s_cs_gpio;
#endif

#ifdef CONFIG_EVE_PD_GPIO
static struct gpio_dt_spec s_pd_gpio;
#endif

/* ===== INIT (platform-level) ===== */

void EVE_HalImpl_initialize(void)
{
    printk("EVE HAL(Zephyr): initialize() - SPI DISABLED FOR TESTING\n");
}

void EVE_HalImpl_release(void)
{
    printk("EVE HAL(Zephyr): release()\n");
}

bool EVE_HalImpl_defaults(EVE_HalParameters *parameters, size_t deviceIdx)
{
    ARG_UNUSED(deviceIdx);
    memset(parameters, 0, sizeof(*parameters));
    return true;
}

bool EVE_HalImpl_open(EVE_HalContext *phost, const EVE_HalParameters *parameters)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(parameters);

    printk("EVE HAL(Zephyr): open() - BYPASSED (SPI disabled)\n");

#ifdef CONFIG_EVE_CS_GPIO
    s_cs_gpio = (struct gpio_dt_spec){
        .port    = DEVICE_DT_GET(DT_NODELABEL(gpio0)),
        .pin     = CONFIG_EVE_CS_PIN,
        .dt_flags= GPIO_ACTIVE_LOW
    };
    if (device_is_ready(s_cs_gpio.port)) {
        gpio_pin_configure_dt(&s_cs_gpio, GPIO_OUTPUT_INACTIVE);
    }
#endif

#ifdef CONFIG_EVE_PD_GPIO
    s_pd_gpio = (struct gpio_dt_spec){
        .port    = DEVICE_DT_GET(DT_NODELABEL(gpio0)),
        .pin     = CONFIG_EVE_PD_PIN,
        .dt_flags= GPIO_ACTIVE_HIGH
    };
    if (device_is_ready(s_pd_gpio.port)) {
        gpio_pin_configure_dt(&s_pd_gpio, GPIO_OUTPUT_ACTIVE);
    }
#endif

    printk("EVE HAL(Zephyr): open() OK - returning true for testing\n");
    return true;
}

void EVE_HalImpl_close(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
    printk("EVE HAL(Zephyr): close()\n");
}

void EVE_HalImpl_idle(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
}

/* ===== TRANSFER FUNCTIONS ===== */

EVE_HAL_EXPORT void EVE_Hal_startTransfer(EVE_HalContext *phost, EVE_TRANSFER_T rw, uint32_t addr)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(rw);
    ARG_UNUSED(addr);
#ifdef CONFIG_EVE_CS_GPIO
    gpio_pin_set_dt(&s_cs_gpio, 1);
#endif
}

EVE_HAL_EXPORT void EVE_Hal_endTransfer(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
#ifdef CONFIG_EVE_CS_GPIO
    gpio_pin_set_dt(&s_cs_gpio, 0);
#endif
}

EVE_HAL_EXPORT uint8_t EVE_Hal_transfer8(EVE_HalContext *phost, uint8_t value)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(value);
    return 0;
}

EVE_HAL_EXPORT uint16_t EVE_Hal_transfer16(EVE_HalContext *phost, uint16_t value)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(value);
    return 0;
}

EVE_HAL_EXPORT uint32_t EVE_Hal_transfer32(EVE_HalContext *phost, uint32_t value)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(value);
    return 0;
}

EVE_HAL_EXPORT void EVE_Hal_flush(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
}

/* ===== MISSING FUNCTIONS - Added as stubs ===== */

EVE_HAL_EXPORT void EVE_Hal_transferMem(EVE_HalContext *phost, uint8_t *result, const uint8_t *buffer, uint32_t size)
{
    ARG_UNUSED(phost);
    if (result && size > 0) {
        memset(result, 0, size);
    }
    ARG_UNUSED(buffer);
}

EVE_HAL_EXPORT void EVE_Hal_transferProgMem(EVE_HalContext *phost, uint8_t *result, eve_progmem_const uint8_t *buffer, uint32_t size)
{
    ARG_UNUSED(phost);
    if (result && size > 0) {
        memset(result, 0, size);
    }
    ARG_UNUSED(buffer);
}

EVE_HAL_EXPORT uint32_t EVE_Hal_transferString(EVE_HalContext *phost, const char *str, uint32_t index, uint32_t size, uint32_t padMask)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(str);
    ARG_UNUSED(index);
    ARG_UNUSED(size);
    ARG_UNUSED(padMask);
    return 0;
}

EVE_HAL_EXPORT void EVE_Hal_hostCommand(EVE_HalContext *phost, uint8_t cmd)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(cmd);
    printk("EVE HAL: hostCommand(0x%02x) - stub\n", cmd);
}

EVE_HAL_EXPORT void EVE_Hal_hostCommandExt3(EVE_HalContext *phost, uint32_t cmd)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(cmd);
    printk("EVE HAL: hostCommandExt3(0x%08x) - stub\n", cmd);
}

EVE_HAL_EXPORT bool EVE_Hal_powerCycle(EVE_HalContext *phost, bool up)
{
    ARG_UNUSED(phost);
    printk("EVE HAL: powerCycle(%s) - stub\n", up ? "up" : "down");
#ifdef CONFIG_EVE_PD_GPIO
    gpio_pin_set_dt(&s_pd_gpio, up ? 1 : 0);
#endif
    return true;
}

EVE_HAL_EXPORT void EVE_Hal_setSPI(EVE_HalContext *phost, EVE_SPI_CHANNELS_T numchnls, uint8_t numdummy)
{
    ARG_UNUSED(phost);
    ARG_UNUSED(numchnls);
    ARG_UNUSED(numdummy);
    printk("EVE HAL: setSPI(channels=%d, dummy=%d) - stub\n", numchnls, numdummy);
}

/* ===== SLEEP/TIMING ===== */

EVE_HAL_EXPORT void EVE_sleep(uint32_t ms)
{
    k_msleep(ms);
}

/* ===== MCU/TIMING ===== */

void EVE_Mcu_initialize(void) {}
void EVE_Mcu_release(void) {}

void EVE_Millis_initialize(void) {}
void EVE_Millis_release(void) {}

EVE_HAL_EXPORT uint32_t EVE_millis(void)
{
    return k_uptime_get_32();
}

EVE_HAL_EXPORT uint64_t EVE_millis64(void)
{
    return k_uptime_get();
}

/* Optional: power-up via PD pin if available */
bool EVE_UtilImpl_bootupDisplayGpio(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
#ifdef CONFIG_EVE_PD_GPIO
    gpio_pin_set_dt(&s_pd_gpio, 1);
#endif
    return true;
}
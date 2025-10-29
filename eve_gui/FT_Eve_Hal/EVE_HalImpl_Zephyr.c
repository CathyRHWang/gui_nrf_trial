/*
 * EVE_HalImpl_Zephyr.c – Zephyr backend for Bridgetek EVE HAL
 * Matches prototypes in EVE_HalImpl.h
 * 
 * FULL VERSION with SPI enabled
 */

#include "EVE_HalImpl.h"
#include "EVE_Platform.h"

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* ===== Static Zephyr state ===== */

static const struct device *s_spi_dev;

static struct spi_cs_control s_cs_ctrl;
static struct spi_config s_spi_cfg = {
    .frequency = 11000000,
    .operation = SPI_WORD_SET(8) | SPI_TRANSFER_MSB | SPI_MODE_CPOL | SPI_MODE_CPHA,
    .slave = 0,
    .cs = NULL,
};

#ifdef CONFIG_EVE_CS_GPIO
static struct gpio_dt_spec s_cs_gpio;
#endif

#ifdef CONFIG_EVE_PD_GPIO
static struct gpio_dt_spec s_pd_gpio;
#endif

/* ===== INIT (platform-level) ===== */

void EVE_HalImpl_initialize(void)
{
    printk("EVE HAL(Zephyr): initialize()\n");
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

    printk("EVE HAL(Zephyr): open()\n");

#if DT_NODE_EXISTS(DT_NODELABEL(bt817_display))
    s_spi_dev = DEVICE_DT_GET(DT_BUS(DT_NODELABEL(bt817_display)));
#  if DT_SPI_DEV_HAS_CS_GPIOS(DT_NODELABEL(bt817_display))
    s_cs_ctrl.gpio  = SPI_CS_GPIOS_DT_SPEC_GET(DT_NODELABEL(bt817_display));
    s_cs_ctrl.delay = 0;
    s_spi_cfg.cs    = &s_cs_ctrl;
#  endif
#elif DT_NODE_HAS_STATUS(DT_NODELABEL(qspi), okay)
    s_spi_dev = DEVICE_DT_GET(DT_NODELABEL(qspi));
#elif DT_NODE_HAS_STATUS(DT_NODELABEL(spi0), okay)
    s_spi_dev = DEVICE_DT_GET(DT_NODELABEL(spi0));
#elif DT_NODE_HAS_STATUS(DT_NODELABEL(spi1), okay)
    s_spi_dev = DEVICE_DT_GET(DT_NODELABEL(spi1));
#else
#  error "No SPI/QSPI DT node found; enable spi0 (or provide bt817_display) in your overlay."
#endif

    if (!device_is_ready(s_spi_dev)) {
        printk("EVE HAL(Zephyr): SPI device not ready\n");
        return false;
    }

#ifdef CONFIG_EVE_CS_GPIO
    s_cs_gpio = (struct gpio_dt_spec){
        .port    = DEVICE_DT_GET(DT_NODELABEL(gpio0)),
        .pin     = CONFIG_EVE_CS_PIN,
        .dt_flags= GPIO_ACTIVE_LOW
    };
    if (!device_is_ready(s_cs_gpio.port) ||
        gpio_pin_configure_dt(&s_cs_gpio, GPIO_OUTPUT_INACTIVE) < 0) {
        printk("EVE HAL(Zephyr): CS GPIO setup failed\n");
        return false;
    }
#endif

#ifdef CONFIG_EVE_PD_GPIO
    s_pd_gpio = (struct gpio_dt_spec){
        .port    = DEVICE_DT_GET(DT_NODELABEL(gpio0)),
        .pin     = CONFIG_EVE_PD_PIN,
        .dt_flags= GPIO_ACTIVE_HIGH
    };
    if (!device_is_ready(s_pd_gpio.port) ||
        gpio_pin_configure_dt(&s_pd_gpio, GPIO_OUTPUT_ACTIVE) < 0) {
        printk("EVE HAL(Zephyr): PD GPIO setup failed\n");
        return false;
    }
#endif

    printk("EVE HAL(Zephyr): open() OK (freq=%u)\n", s_spi_cfg.frequency);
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

    struct spi_buf txb = { .buf = &value, .len = 1 };
    struct spi_buf_set tx = { .buffers = &txb, .count = 1 };

    uint8_t rxv = 0;
    struct spi_buf rxb = { .buf = &rxv, .len = 1 };
    struct spi_buf_set rx = { .buffers = &rxb, .count = 1 };

    int ret = spi_transceive(s_spi_dev, &s_spi_cfg, &tx, &rx);
    if (ret < 0) printk("EVE HAL: transfer8 err %d\n", ret);
    return rxv;
}

EVE_HAL_EXPORT uint16_t EVE_Hal_transfer16(EVE_HalContext *phost, uint16_t value)
{
    ARG_UNUSED(phost);

    uint8_t txbuf[2] = { (uint8_t)(value >> 8), (uint8_t)(value) };
    uint8_t rxbuf[2] = { 0, 0 };

    struct spi_buf txb = { .buf = txbuf, .len = 2 };
    struct spi_buf_set tx = { .buffers = &txb, .count = 1 };
    struct spi_buf rxb = { .buf = rxbuf, .len = 2 };
    struct spi_buf_set rx = { .buffers = &rxb, .count = 1 };

    int ret = spi_transceive(s_spi_dev, &s_spi_cfg, &tx, &rx);
    if (ret < 0) printk("EVE HAL: transfer16 err %d\n", ret);
    return ((uint16_t)rxbuf[0] << 8) | rxbuf[1];
}

EVE_HAL_EXPORT uint32_t EVE_Hal_transfer32(EVE_HalContext *phost, uint32_t value)
{
    ARG_UNUSED(phost);

    uint8_t txbuf[4] = {
        (uint8_t)(value >> 24), (uint8_t)(value >> 16),
        (uint8_t)(value >> 8),  (uint8_t)(value)
    };
    uint8_t rxbuf[4] = { 0, 0, 0, 0 };

    struct spi_buf txb = { .buf = txbuf, .len = 4 };
    struct spi_buf_set tx = { .buffers = &txb, .count = 1 };
    struct spi_buf rxb = { .buf = rxbuf, .len = 4 };
    struct spi_buf_set rx = { .buffers = &rxb, .count = 1 };

    int ret = spi_transceive(s_spi_dev, &s_spi_cfg, &tx, &rx);
    if (ret < 0) printk("EVE HAL: transfer32 err %d\n", ret);
    return ((uint32_t)rxbuf[0] << 24) | ((uint32_t)rxbuf[1] << 16) |
           ((uint32_t)rxbuf[2] << 8)  |  (uint32_t)rxbuf[3];
}

EVE_HAL_EXPORT void EVE_Hal_flush(EVE_HalContext *phost)
{
    ARG_UNUSED(phost);
}

/* ===== EXTENDED TRANSFER FUNCTIONS ===== */

EVE_HAL_EXPORT void EVE_Hal_transferMem(EVE_HalContext *phost, uint8_t *result, const uint8_t *buffer, uint32_t size)
{
    ARG_UNUSED(phost);
    
    if (size == 0) return;

    struct spi_buf_set tx = { .buffers = NULL, .count = 0 };
    struct spi_buf_set rx = { .buffers = NULL, .count = 0 };

    struct spi_buf txb, rxb;

    if (buffer) {
        txb.buf = (void*)buffer;
        txb.len = size;
        tx.buffers = &txb;
        tx.count = 1;
    }

    if (result) {
        rxb.buf = result;
        rxb.len = size;
        rx.buffers = &rxb;
        rx.count = 1;
    }

    if (buffer && result) {
        spi_transceive(s_spi_dev, &s_spi_cfg, &tx, &rx);
    } else if (buffer) {
        spi_write(s_spi_dev, &s_spi_cfg, &tx);
    } else if (result) {
        spi_read(s_spi_dev, &s_spi_cfg, &rx);
    }
}

EVE_HAL_EXPORT void EVE_Hal_transferProgMem(EVE_HalContext *phost, uint8_t *result, eve_progmem_const uint8_t *buffer, uint32_t size)
{
    // On Zephyr, progmem is same as regular memory
    EVE_Hal_transferMem(phost, result, buffer, size);
}

EVE_HAL_EXPORT uint32_t EVE_Hal_transferString(EVE_HalContext *phost, const char *str, uint32_t index, uint32_t size, uint32_t padMask)
{
    ARG_UNUSED(phost);
    
    if (!str) return 0;

    uint32_t length = 0;
    uint32_t i;
    
    // Transfer string starting from index
    for (i = index; str[i] != '\0' && length < size; i++, length++) {
        EVE_Hal_transfer8(phost, (uint8_t)str[i]);
    }
    
    // Add null terminator
    EVE_Hal_transfer8(phost, 0);
    length++;
    
    // Pad to alignment
    while (length & padMask) {
        EVE_Hal_transfer8(phost, 0);
        length++;
    }
    
    return length;
}

EVE_HAL_EXPORT void EVE_Hal_hostCommand(EVE_HalContext *phost, uint8_t cmd)
{
    ARG_UNUSED(phost);
    
    uint8_t hcmd[3] = { cmd, 0, 0 };
    struct spi_buf txb = { .buf = hcmd, .len = 3 };
    struct spi_buf_set tx = { .buffers = &txb, .count = 1 };
    
    spi_write(s_spi_dev, &s_spi_cfg, &tx);
}

EVE_HAL_EXPORT void EVE_Hal_hostCommandExt3(EVE_HalContext *phost, uint32_t cmd)
{
    ARG_UNUSED(phost);
    
    uint8_t hcmd[3] = { 
        (uint8_t)(cmd & 0xFF),
        (uint8_t)((cmd >> 8) & 0xFF),
        (uint8_t)((cmd >> 16) & 0xFF)
    };
    struct spi_buf txb = { .buf = hcmd, .len = 3 };
    struct spi_buf_set tx = { .buffers = &txb, .count = 1 };
    
    spi_write(s_spi_dev, &s_spi_cfg, &tx);
}

EVE_HAL_EXPORT bool EVE_Hal_powerCycle(EVE_HalContext *phost, bool up)
{
    ARG_UNUSED(phost);
    printk("EVE HAL: powerCycle(%s)\n", up ? "up" : "down");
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
    // Zephyr SPI driver handles this automatically
    printk("EVE HAL: setSPI(channels=%d, dummy=%d)\n", numchnls, numdummy);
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
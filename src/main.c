/*
 * main.c
 * Main application entry point for nRF54H20 with BT817 EVE GUI
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* EVE GUI function declarations */
extern int eve_gui_init(void);
extern void eve_gui_loop(void);
extern void eve_gui_close(void);

int main(void)
{
    printk("\n");
    printk("======================================\n");
    printk("  nRF54H20 + BT817 EVE GUI Demo\n");
    printk("  Display: 1280x800\n");
    printk("  Interface: QSPI\n");
    printk("======================================\n");
    printk("\n");
    
    printk("System initialized, starting EVE GUI...\n");
    
    /* Initialize the EVE GUI system */
    if (eve_gui_init() != 0)
    {
        printk("\n");
        printk("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        printk("  ERROR: Failed to initialize EVE GUI\n");
        printk("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        printk("\n");
        printk("Check:\n");
        printk("  1. QSPI connections\n");
        printk("  2. Display power\n");
        printk("  3. Pin configurations\n");
        printk("\n");
        return -1;
    }
    
    printk("\n");
    printk("EVE GUI initialized successfully!\n");
    printk("Starting main display loop...\n");
    printk("\n");
    
    /* Run the main GUI loop */
    /* This function will loop indefinitely, updating and rendering the UI */
    eve_gui_loop();
    
    /* Cleanup (should never reach here in normal operation) */
    printk("Main loop exited, cleaning up...\n");
    eve_gui_close();
    
    return 0;
}
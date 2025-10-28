/*
 * App_Zephyr.c
 * Zephyr RTOS wrapper for EVE GUI Application
 * Replaces the PC-specific main() function from App__Generated.c
 */

#include "App.h"
#include "DefaultTheme.h"
#include "Ft_Esd_Theme.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

// Application instance and context
static App application;
static Esd_Context s_Esd;

// Forward declarations
void App__Start(App *context);
extern void Ft_Esd_Theme_SetCurrent(Ft_Esd_Theme *);

/**
 * Initialize and start the application
 */
void App__Start(App *context)
{
    printk("EVE GUI: Starting application\n");
    App__Initializer(context);
    App_Start(context);
}

/**
 * Initialize the EVE GUI system for Zephyr
 * Returns 0 on success, negative on error
 */
int eve_gui_init(void)
{
    printk("EVE GUI: Initializing for BT817 (1280x800)...\n");
    
    // Initialize ESD framework
    Esd_Initialize();
    printk("EVE GUI: ESD framework initialized\n");
    
    // Setup parameters
    Esd_Parameters ep;
    Esd_Defaults(&ep);
    
    // Set application context and callbacks
    ep.UserContext = &application;
    ep.Start = (Esd_Callback)App__Start;
    ep.Update = (Esd_Callback)App_Update;
    ep.Render = (Esd_Callback)App_Render;
    ep.Idle = (Esd_Callback)App_Idle;
    ep.End = (Esd_Callback)App_End;
    
    // Note: Display size (1280x800) is configured in EVE HAL initialization
    // The Esd_Parameters structure uses the host configuration from EVE
    
    printk("EVE GUI: Opening ESD context...\n");
    
    // Open the ESD context
    if (!Esd_Open(&s_Esd, &ep))
    {
        printk("ERROR: Failed to open ESD context\n");
        return -1;
    }
    
    printk("EVE GUI: Initialized successfully!\n");
    printk("EVE GUI: Display resolution: 1280x800\n");
    
    return 0;
}

/**
 * Main GUI loop - runs continuously
 * This will update and render the UI
 */
void eve_gui_loop(void)
{
    printk("EVE GUI: Starting main loop\n");
    
    // Main application loop
    Esd_Loop(&s_Esd);
    
    // If we exit the loop (shouldn't happen normally)
    printk("EVE GUI: Main loop exited\n");
}

/**
 * Run one iteration of the GUI loop
 * Use this if you want to manually control the loop
 */
void eve_gui_update(void)
{
    if (s_Esd.Update) {
        s_Esd.Update(s_Esd.UserContext);
    }
    if (s_Esd.Render) {
        s_Esd.Render(s_Esd.UserContext);
    }
    if (s_Esd.Idle) {
        s_Esd.Idle(s_Esd.UserContext);
    }
}

/**
 * Close and cleanup the EVE GUI
 */
void eve_gui_close(void)
{
    printk("EVE GUI: Closing\n");
    Esd_Close(&s_Esd);
    Esd_Release();
    printk("EVE GUI: Closed successfully\n");
}

/* end of file */
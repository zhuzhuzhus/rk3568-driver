#include <linux/init.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/iopoll.h>
#include <linux/module.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/regulator/consumer.h>
#include <linux/spi/spi.h>

#include <video/display_timing.h>
#include <video/mipi_display.h>
#include <video/of_display_timing.h>
#include <video/videomode.h>

#include <drm/drm_crtc.h>
#include <drm/drm_device.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_panel.h>
#include <drm/drm_dsc.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Z jl");
MODULE_DESCRIPTION("A simple Hello World Kernel Module");

static int __init hello_init(void) {
    // int err;

    printk(KERN_INFO "Hello, kernel module loaded!\n");
    // err = mipi_dsi_driver_register(&panel_simple_dsi_driver);
    // if (err < 0)
        // return err;

    return 0;
}

static void __exit hello_exit(void) {
    printk(KERN_INFO "Goodbye, kernel module unloaded!\n");
    // mipi_dsi_driver_unregister(&panel_simple_dsi_driver);
}

module_init(hello_init);
module_exit(hello_exit);

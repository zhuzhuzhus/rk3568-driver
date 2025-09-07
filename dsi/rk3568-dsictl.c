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
#include "rk3568-dsictl.h"
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Z jl");
MODULE_DESCRIPTION("A dsi control driver");

static int panel_simple_dsi_probe(struct mipi_dsi_device *dsi)
{
    return 0;
}

static int panel_simple_dsi_remove(struct mipi_dsi_device *dsi)
{
    return 0;
}

static void panel_simple_dsi_shutdown(struct mipi_dsi_device *dsi)
{
    
}

static const struct of_device_id dsi_of_match[] = {
	{
		.compatible = "simple-panel-dsi",
		.data = NULL,
	}, {
		/* sentinel */
	}
};

static struct mipi_dsi_driver panel_simple_dsi_driver = {
	.driver = {
		.name = "panel-simple-dsi",
		.of_match_table = dsi_of_match,
	},
	.probe = panel_simple_dsi_probe,
	.remove = panel_simple_dsi_remove,
	.shutdown = panel_simple_dsi_shutdown,
};

static int __init rk3568_dsi_ctl_init(void) { 
    int err;

    printk(KERN_INFO "Hello, kernel module loaded!\n");
    err = mipi_dsi_driver_register(&panel_simple_dsi_driver);
    if (err < 0)
        return err;

    return 0;
}

static void __exit rk3568_dsi_ctl_exit(void) {
    printk(KERN_INFO "Goodbye, kernel module unloaded!\n");
    mipi_dsi_driver_unregister(&panel_simple_dsi_driver);
}

module_init(rk3568_dsi_ctl_init);
module_exit(rk3568_dsi_ctl_exit);

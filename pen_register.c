#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/usb.h>

// Define the USB device IDs supported by the driver
static const struct usb_device_id pen_table[] = {
    { USB_DEVICE(0x0781, 0x5567) }, 
    {} // Terminating entry
};
MODULE_DEVICE_TABLE(usb, pen_table);

// Probe function when the USB device is connected
static int pen_probe(struct usb_interface *interface, const struct usb_device_id *id)
{
    printk(KERN_INFO "Pen drive (%04X:%04X) plugged\n", id->idVendor, id->idProduct);
    return 0;
}

// Disconnect function when the USB device is removed
static void pen_disconnect(struct usb_interface *interface)
{
    printk(KERN_INFO "Pen drive removed\n");
}

// Define the USB driver
static struct usb_driver pen_driver = {
    .name = "pen_driver",
    .id_table = pen_table,
    .probe = pen_probe,
    .disconnect = pen_disconnect,
};

// Initialize the driver (register the driver)
static int __init pen_init(void)
{
    return usb_register(&pen_driver);
}

// Cleanup the driver (deregister the driver)
static void __exit pen_exit(void)
{
    usb_deregister(&pen_driver);
}

module_init(pen_init);
module_exit(pen_exit);



# Project: Simple USB Pen Drive Driver for Linux

This project demonstrates the process of creating, compiling, and loading a basic kernel module that acts as a driver for a specific USB pen drive on a Linux system. The driver identifies the device upon connection and removal, printing messages to the kernel log.

The target device for this demonstration is a **SanDisk Corp. Cruzer Blade** USB drive.

---

## Table of Contents
1.  [Prerequisites](#prerequisites)
2.  [Step 1: Identifying the USB Device](#step-1-identifying-the-usb-device)
3.  [Step 2: Inspecting Kernel Information](#step-2-inspecting-kernel-information)
4.  [Step 3: Finding the Existing Driver](#step-3-finding-the-existing-driver)
5.  [Step 4: The Custom Driver Code (`pen_register.c`)](#step-4-the-custom-driver-code-pen_registerc)
6.  [Step 5: The Makefile](#step-5-the-makefile)
7.  [Step 6: Compiling, Loading, and Testing the Driver](#step-6-compiling-loading-and-testing-the-driver)

---

## Prerequisites
* A Linux environment (e.g., Ubuntu).
* Kernel headers corresponding to your kernel version (`linux-headers-$(uname -r)`).
* Build essentials (`build-essential`).
* A USB device to test with (this guide uses a SanDisk Cruzer Blade).

## Step 1: Identifying the USB Device

Before writing a driver, we need to uniquely identify the hardware. For USB devices, this is done using the **Vendor ID** and **Product ID**.

1.  Open a terminal and run `lsusb` to list all connected USB devices.
2.  Run `lsusb -t` to view the devices in a hierarchical tree, which also shows which kernel drivers are currently in use.

From the output, we can identify our target device: **SanDisk Corp. Cruzer Blade**.

![lsusb and lsusb -t output](./images/Picture1.jpg)

The key line is:
`Bus 003 Device 002: ID 0781:5567 SanDisk Corp. Cruzer Blade`

* **Vendor ID**: `0781`
* **Product ID**: `5567`

![Highlighting the Vendor and Product ID](./images/Picture3.jpg)

These IDs are crucial for our driver to know which device it should bind to.

## Step 2: Inspecting Kernel Information

To see how the Linux kernel manages storage devices, we can use a few more commands:
* `modinfo usb-storage | grep version`: Shows version information for the generic `usb-storage` driver.
* `lsblk -o NAME,MAJ:MIN`: Lists block devices with their **major** and **minor** numbers. These numbers are the kernel's internal identifiers for devices.

![modinfo and lsblk output](./images/Picture2.jpg)

## Step 3: Finding the Existing Driver

Using the major:minor numbers from `lsblk`, we can find out which driver is currently controlling our device. In the `lsblk` output, our pen drive is identified as `sdb` with major:minor number `8:16`.

We use the `readlink` command to follow the symbolic links in the `/sys` filesystem to find the driver file.

```bash
readlink /sys/dev/block/8:16/device/driver
```

![readlink output showing the current driver](./images/Picture4.jpg)

The output `../../../../bus/scsi/drivers/sd` shows that the generic SCSI disk (`sd`) driver is handling the device. Our goal is to have our custom driver recognize the device first.

## Step 4: The Custom Driver Code (`pen_register.c`)

This is the core of our project. The C code defines a simple kernel module.

**Key Components:**
* `pen_table`: A `usb_device_id` structure that holds the Vendor ID (`0x0781`) and Product ID (`0x5567`) of our SanDisk drive.
* `pen_probe`: This function is called by the kernel when a USB device matching our ID table is plugged in. It prints a "plugged" message to the kernel log.
* `pen_disconnect`: This function is called when the device is removed. It prints a "removed" message.
* `pen_driver`: A `usb_driver` structure that registers our functions and ID table with the USB core.
* `pen_init` & `pen_exit`: Standard module initialization and cleanup functions that register/deregister our USB driver.

![The C code for the custom USB driver](./images/Picture5.jpg)

## Step 5: The Makefile

To compile the kernel module, we use a simple `Makefile`. This file tells the `make` command how to build our `pen_register.o` object file into a loadable kernel module (`.ko` file).

```makefile
obj-m += pen_register.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
```

## Step 6: Compiling, Loading, and Testing the Driver

Now we put it all together.

1.  **Compile the driver:** Run the `make` command in the directory containing `pen_register.c` and `Makefile`. This will create a `pen_register.ko` file.
2.  **Load the driver:** Use `sudo insmod pen_register.ko` to load the module into the kernel.
3.  **Test the driver:**
    * Plug in the SanDisk USB drive.
    * Run `dmesg` to view the kernel log. You should see our "Pen drive ... plugged" message.
    * You can also inspect `/proc/bus/usb/devices` to see that our `pen_driver` is now associated with the device.
4.  **Unload the driver:**
    * Remove the USB drive. `dmesg` will now show the "Pen drive removed" message.
    * Run `sudo rmmod pen_register` to unload the module from the kernel.

The following image shows the expected output from these commands, demonstrating that our driver is working correctly.

![Terminal output showing dmesg, device info, and rmmod](./images/Picture6.jpg)

This completes the process of creating and testing a simple USB device driver on Linux.

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <asm/io.h>
#include "io_defs.h"


static long proxy_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    struct io_req req;

    // Copy data from user space to kernel space
    if (copy_from_user(&req, (struct io_req __user *)arg, sizeof(req))) {
        return -EFAULT;
    }

    // Perform the Hardware I/O
    switch (cmd) {
        case IO_WRITE:
            // Write byte to port
            outb(req.value, req.port);
            // pr_info("io_proxy: outb(0x%02x, 0x%04x)\n", req.value, req.port); // Debug only
            break;

        case IO_READ:
            // Read byte from port
            req.value = inb(req.port);
            // Copy the result back to user space
            if (copy_to_user((struct io_req __user *)arg, &req, sizeof(req))) {
                return -EFAULT;
            }
            break;

        default:
            return -EINVAL;
    }

    return 0;
}

// File operations structure
static const struct file_operations fops = {
    .owner          = THIS_MODULE,
    .unlocked_ioctl = proxy_ioctl,
};

// Misc device structure
// This handles creating /dev/io_proxy automatically
static struct miscdevice proxy_device = {
    .minor = MISC_DYNAMIC_MINOR,
    .name  = "io_proxy",
    .fops  = &fops,
};

static int __init proxy_init(void)
{
    int error;
    error = misc_register(&proxy_device);
    if (error) {
        pr_err("io_proxy: failed to register device\n");
        return error;
    }
    pr_info("io_proxy: loaded. device at /dev/io_proxy\n");
    return 0;
}

static void __exit proxy_exit(void)
{
    misc_deregister(&proxy_device);
    pr_info("io_proxy: unloaded\n");
}

module_init(proxy_init);
module_exit(proxy_exit);

MODULE_LICENSE("MIT");
MODULE_AUTHOR("Timothy Lassiter");
MODULE_DESCRIPTION("Proxy for inb/outb execution in Lockdown mode");
MODULE_VERSION("1.0");
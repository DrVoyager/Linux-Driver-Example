#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("AI");
MODULE_DESCRIPTION("Simple character driver");
MODULE_VERSION("1.0");

#define DEVICE_NAME "simple_char"
#define BUFFER_SIZE 1024

static int major_number;
static char kernel_buffer[BUFFER_SIZE];
static size_t buffer_len = 0;

static int device_open(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "simple_char: device opened\n");
    return 0;
}

static int device_release(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "simple_char: device closed\n");
    return 0;
}

static ssize_t device_read(struct file *file, char __user *buffer, size_t len, loff_t *offset)
{
    ssize_t bytes_read;

    if (*offset >= buffer_len)
        return 0;

    bytes_read = min(len, buffer_len - (size_t)*offset);

    if (copy_to_user(buffer, kernel_buffer + *offset, bytes_read)) {
        printk(KERN_ALERT "simple_char: copy_to_user failed\n");
        return -EFAULT;
    }

    *offset += bytes_read;
    printk(KERN_INFO "simple_char: read %zu bytes\n", bytes_read);
    return bytes_read;
}

static ssize_t device_write(struct file *file, const char __user *buffer, size_t len, loff_t *offset)
{
    size_t bytes_to_write = min(len, (size_t)(BUFFER_SIZE - 1));

    if (copy_from_user(kernel_buffer, buffer, bytes_to_write)) {
        printk(KERN_ALERT "simple_char: copy_from_user failed\n");
        return -EFAULT;
    }

    kernel_buffer[bytes_to_write] = '\0';
    buffer_len = bytes_to_write;

    printk(KERN_INFO "simple_char: wrote %zu bytes\n", bytes_to_write);
    return bytes_to_write;
}

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = device_open,
    .release = device_release,
    .read    = device_read,
    .write   = device_write,
};

static int __init simple_init(void)
{
    major_number = register_chrdev(0, DEVICE_NAME, &fops);
    if (major_number < 0) {
        printk(KERN_ALERT "simple_char: failed to register device\n");
        return major_number;
    }

    printk(KERN_INFO "simple_char: registered with major number %d\n", major_number);
    printk(KERN_INFO "simple_char: create device with: sudo mknod /dev/%s c %d 0\n",
           DEVICE_NAME, major_number);
    return 0;
}

static void __exit simple_exit(void)
{
    unregister_chrdev(major_number, DEVICE_NAME);
    printk(KERN_INFO "simple_char: unregistered\n");
}

module_init(simple_init);
module_exit(simple_exit);

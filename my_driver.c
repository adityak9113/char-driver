#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>

#define BUFFER_SIZE 1024
static char kernel_buffer[BUFFER_SIZE];
static int buffer_len = 0;
static dev_t my_driver_major_minor_numbers;
static struct cdev my_driver_cdev;


MODULE_LICENSE("GPL");

static int my_open(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "my_driver: device opened\n");
    return 0;
}

static int my_release(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "my_driver: device closed\n");
    return 0;
}
static ssize_t my_write(struct file *file, const char __user *user_buf,
                         size_t count, loff_t *offset)
{
    buffer_len = min((int)count, BUFFER_SIZE);

    if (copy_from_user(kernel_buffer, user_buf, buffer_len))
        return -EFAULT;

    printk(KERN_INFO "my_driver: received %d bytes\n", buffer_len);
    return buffer_len;
}

static ssize_t my_read(struct file *file, char __user *user_buf,
                        size_t count, loff_t *offset)
{
    int bytes_to_read = min((int)count, buffer_len);

    if (copy_to_user(user_buf, kernel_buffer, bytes_to_read))
        return -EFAULT;

    printk(KERN_INFO "my_driver: sent %d bytes\n", bytes_to_read);
    return bytes_to_read;
}
static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = my_open,
    .release = my_release,
    .read    = my_read,
    .write   = my_write,
};

static int __init my_driver_init(void)
{
    cdev_init(&my_driver_cdev,&fops);

    alloc_chrdev_region(&my_driver_major_minor_numbers,0,1,"my_driver");

    printk(KERN_INFO "my_driver: major=%d minor=%d\n",
    MAJOR(my_driver_major_minor_numbers), MINOR(my_driver_major_minor_numbers)); 
    

    cdev_add(&my_driver_cdev, my_driver_major_minor_numbers, 1);
    printk(KERN_INFO "my_driver: loaded\n");

    return 0;
}

static void __exit my_driver_exit(void)
{
        cdev_del(&my_driver_cdev);
        unregister_chrdev_region(my_driver_major_minor_numbers, 1);

    printk(KERN_INFO "My driver exited\n");
}



module_init(my_driver_init);
module_exit(my_driver_exit);

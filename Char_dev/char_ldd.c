#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("CHAR DEVICE DRIVER");
#define max_size 50
char kmsg_buffer[max_size];
size_t data_size;
static ssize_t ldd_read(struct file *file, char __user *user_buffer, size_t count, loff_t * offset);
static ssize_t ldd_write(struct file *file, const char __user *user_buffer, size_t count, loff_t * offset);
static int ldd_open(struct inode * inode, struct file *file)
{
    printk(KERN_INFO "char_ldd file has opened\n");
    return 0;
}

static ssize_t ldd_read(struct file *file, char __user *user_buffer, size_t count, loff_t * offset)
{
    printk(KERN_INFO "Read is happening\n");
    if(*offset >= data_size)
    {
        return 0;
    }
    size_t to_copy;
    if(count > (data_size - *offset))
    {
        to_copy = data_size - *offset;
    }
    else
    {
        to_copy = count;
    }
    if(copy_to_user(user_buffer,kmsg_buffer + *offset,to_copy))
    {
        printk(KERN_ERR "Unable to copy from kernel to user buffer\n");
        return -EFAULT;
    }
    *offset += to_copy;
    return to_copy;
}

static ssize_t ldd_write(struct file *file, const char __user *user_buffer, size_t count, loff_t * offset)
{
    printk(KERN_INFO "Write will happen\n");
    size_t bytes_to_copy;
    if(count>max_size)
    {
        bytes_to_copy = max_size;
    }
    else
    {
        bytes_to_copy = count;
    }
    if(copy_from_user(kmsg_buffer,user_buffer,bytes_to_copy))
    {
        printk(KERN_ERR "Unable to write from user to kernel buffer\n");
        return -EFAULT;
    }
    data_size = bytes_to_copy;
    if (bytes_to_copy < max_size)
    kmsg_buffer[bytes_to_copy] = '\0';
    return bytes_to_copy;

}
struct file_operations fops ={
    .owner = THIS_MODULE,
    .open = ldd_open,
    .read = ldd_read,
    .write = ldd_write
};
dev_t my_device_number;
struct cdev my_cdev;
struct class *my_class;
struct device *my_dev;
static int ldd_init_module(void)
{
    printk(KERN_INFO "Hello from the init module\n");
    if(alloc_chrdev_region(&my_device_number,0,1,"ldd_device")<0)
    {
        printk(KERN_ERR "Unable to allocate region\n");
        return -EFAULT;
    }
    printk(KERN_INFO "MAJOR:%d MINOR:%d\n",MAJOR(my_device_number),MINOR(my_device_number));
    cdev_init(&my_cdev,&fops);
    if(cdev_add(&my_cdev,my_device_number,1)<0)
    {
        printk(KERN_ERR "Unable to register\n");
        unregister_chrdev_region(my_device_number,1);
        return -EFAULT;
    }
    my_class = class_create("my_ldd_class");
    if(IS_ERR(my_class))
    {
        printk(KERN_ERR "Unable to create class\n");
        cdev_del(&my_cdev);
        unregister_chrdev_region(my_device_number,1);
        return PTR_ERR(my_class);
    }
    my_dev = device_create(my_class,NULL,my_device_number,NULL, "ldd_device");
    if(IS_ERR(my_dev))
    {
        printk(KERN_ERR "Unable to create device\n");
        class_destroy(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(my_device_number,1);
        return PTR_ERR(my_dev);

    }
    return 0;
}

static void ldd_exit_module(void)
{
    device_destroy(my_class,my_device_number);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(my_device_number,1);
    printk(KERN_INFO "Bye from the exit module\n");
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
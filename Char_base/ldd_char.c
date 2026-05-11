#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("FIRST CHAR DEVICE DRIVER");

#define max_size 50
char kmsg_buffer[max_size]={0};
dev_t my_driver_number;
struct cdev my_cdev;


static int ldd_open(struct inode *, struct file *);
static ssize_t ldd_read(struct file *, char __user *, size_t, loff_t *);
static ssize_t ldd_write(struct file *, const char __user *, size_t, loff_t *);
static int ldd_open(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "ldd_driver file is opened\n");
    return 0;
}

static ssize_t ldd_write(struct file *file, const char __user* user_buffer, size_t count, loff_t * offset)
{
    printk(KERN_INFO "LDD write is happening\n");

    size_t bytes_to_copy;

    if(count > max_size)
    {
        bytes_to_copy = max_size;
    }
    else
    {
        bytes_to_copy = count;
    }

    if(copy_from_user(kmsg_buffer,user_buffer,bytes_to_copy))
    {
        printk(KERN_ERR "Unable to copy from user to kernel\n");
        return -EFAULT;
    }
    kmsg_buffer[bytes_to_copy-1] = '\0';
    return bytes_to_copy;
}

static ssize_t ldd_read(struct file *file, char __user *user_buffer, size_t count, loff_t *offset)
{
    printk(KERN_INFO "LDD Read is happening\n");
    //strcpy(kmsg_buffer,"ACK!kernel to user\n");
    size_t len = strlen(kmsg_buffer);
    if(*offset>=len)
    {
        return 0;
    }
    size_t to_copy;
    if(count > len)
    {
        to_copy = len;
    }
    else
    {
        to_copy = count;
    }

    if(copy_to_user(user_buffer,kmsg_buffer,to_copy))
    {
        printk(KERN_ERR "Unable to copy to user from kernel buffer\n");
        return -EFAULT;
    }
    *offset+=to_copy;
    return to_copy;
}
struct file_operations fops ={
    .owner = THIS_MODULE,
    .open = ldd_open,
    .read = ldd_read,
    .write = ldd_write
};
static int ldd_init_module(void)
{
    printk(KERN_INFO "Hello from init module\n");
    if(alloc_chrdev_region(&my_driver_number,0,1,"ldd_driver")<0)
    {
        printk(KERN_ERR "UNABLE TO ALLOCATE\n");
        return -EFAULT;
    }
    printk("Major:%d Minor: %d\n",MAJOR(my_driver_number),MINOR(my_driver_number));

    cdev_init(&my_cdev,&fops);
    if(cdev_add(&my_cdev,my_driver_number,1)<0)
    {
        printk(KERN_ERR "Unable to register\n");
        unregister_chrdev_region(my_driver_number,1);
        return -EFAULT;
    }

    return 0;
}

static void ldd_exit_module(void)
{
    cdev_del(&my_cdev);
    unregister_chrdev_region(my_driver_number,1);
    printk(KERN_INFO "Bye bye from exit module\n");
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
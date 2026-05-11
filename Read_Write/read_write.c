#include <linux/init.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("READ WRITE OPERATION IMPLEMENTATION");

#define max_size 100
static char msg[max_size] = {0};
struct proc_dir_entry *custom_proc_node;
ssize_t	ldd_read(struct file *, char __user *, size_t, loff_t *);
ssize_t	ldd_write(struct file *, const char __user *, size_t, loff_t *);

ssize_t	ldd_write(struct file *file,
                  const char __user *user_buffer,
                  size_t count,
                  loff_t *offset)
{
    ssize_t bytes_to_copy;
    if(count > max_size)
    {
        bytes_to_copy = max_size;
    }
    else
    {
        bytes_to_copy = count;
    }
    printk(KERN_INFO "LDD write will happen\n");
    if(copy_from_user(msg,user_buffer,bytes_to_copy))
    return -EFAULT;

    if (bytes_to_copy > 0)
    msg[bytes_to_copy - 1] = '\0';
    printk(KERN_INFO "Received from user: %s\n",msg);

    return bytes_to_copy;
}
ssize_t ldd_read(struct file *file,
                     char __user *user_buffer,
                     size_t count,
                     loff_t *offset)
{
    ssize_t len = strlen(msg);
    if(*offset >=len)
    {
        return 0;
    }
    ssize_t to_copy;
    if(count > len)
    {
        to_copy = len;
    }
    else
    {
        to_copy = count;
    }
    if(copy_to_user(user_buffer,msg,to_copy))
        return -EFAULT;
    *offset+=to_copy;
    return to_copy;
}

struct proc_ops driver_proc_ops = {
    .proc_read = ldd_read,
    .proc_write = ldd_write
};

static int ldd_init_module(void)
{
    printk(KERN_INFO "Hello From read write init module\n");
    custom_proc_node = proc_create("ldd_driver", 
                      0666, 
                      NULL, 
                      &driver_proc_ops); // mode 0666 is read + write if 0 means no permission but sometimes read works but write fails
    return 0;
}

static void ldd_exit_module(void)
{
    printk(KERN_INFO "Bye bye! From read write exit module\n");
    proc_remove(custom_proc_node);
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
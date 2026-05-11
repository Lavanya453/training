#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("FIRST WRITE MODULE");
#define max_size 100
static char msg[max_size];
struct proc_dir_entry *custom_proc_node;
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
    printk("LDD write will happen\n");
    ssize_t result;
    result = copy_from_user(msg,user_buffer,bytes_to_copy);

    printk("Received from user: %s\n",msg);

    return bytes_to_copy;
}
struct proc_ops driver_proc_ops ={
    .proc_write = ldd_write
};
static int ldd_init_module(void)
{
    printk("Hello from write init module\n");
    custom_proc_node = proc_create("ldd_driver", 
                                   0666, 
                                   NULL, 
                                   &driver_proc_ops);
    return 0;
}

static void ldd_exit_module(void)
{
    printk("Bye bye from write exit module\n");
    proc_remove(custom_proc_node);
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
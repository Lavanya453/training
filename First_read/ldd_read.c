#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("FIRST READ OPERATION IMPLEMENTATION");

static struct proc_dir_entry *custom_proc_node;
ssize_t	ldd_read(struct file *, char __user *, size_t, loff_t *);

ssize_t ldd_read(struct file *file,
                     char __user *user_buffer,
                     size_t count,
                     loff_t *offset)
{
    printk("LDD read will happen\n");
    char msg[] = "ACK!LDD_READ_MODULE\n";
    ssize_t len = strlen(msg);
    if(*offset >=len)
    {
        return 0;
    }
    ssize_t result;
    result = copy_to_user(user_buffer,msg,len);
    *offset+=len;
    return len;
}

struct proc_ops driver_proc_ops = {
    .proc_read = ldd_read
};

static int ldd_init_module(void)
{
    printk("Hello From read init module\n");
    custom_proc_node = proc_create("ldd_driver", 
                      0666, 
                      NULL, 
                      &driver_proc_ops); // mode 0666 is read + write if 0 means no permission but sometimes read works but write fails
    return 0;
}

static void ldd_exit_module(void)
{
    printk("Bye bye! From read exit module\n");
    proc_remove(custom_proc_node);
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
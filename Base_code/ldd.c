#include <linux/init.h>
#include <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("LAVANYA_VENU");
MODULE_DESCRIPTION("FIRST LDD CODE");

static int ldd_init_module(void)
{
    printk("Hello I am from init module\n");
    return 0;
}

static void ldd_exit_module(void)
{
    printk("Bye Bye! I am from exit module");
}

module_init(ldd_init_module);
module_exit(ldd_exit_module);
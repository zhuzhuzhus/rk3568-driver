#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/smp.h>

static void smp_test_func(void *info)
{
    int cpu = smp_processor_id();
    printk("CPU%d executed callback, info=%s\n",
            cpu, (char *)info);
}

static int __init smp_test_init(void)
{
    int cpu;
    printk("SMP Call Function Any Test Module Loaded\n");

    for_each_online_cpu(cpu) {
        printk("Sending task to CPU%d...\n", cpu);
        smp_call_function_any(cpumask_of(cpu),
                              smp_test_func,
                              "Hello SMP",
                              1 );
    }

    printk("All CPUs have executed the callback.\n");
    return 0;
}

static void __exit smp_test_exit(void)
{
    printk("SMP Call Function Any Test Module Unloaded.\n");
}

module_init(smp_test_init);
module_exit(smp_test_exit);

MODULE_LICENSE("GPL");
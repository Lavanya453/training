extern int main();

extern unsigned int _sidata;
extern unsigned int _sdata;
extern unsigned int _edata;
extern unsigned int _sbss;
extern unsigned int _ebss;

extern unsigned int _estack;

void Reset_Handler(void);

__attribute__((section(".isr_vector")))
const unsigned int vector_table[]=
{
    (unsigned int)&_estack,     /* Initial Stack Pointer */
    (unsigned int)Reset_Handler /* Reset Handler */
};
void Reset_Handler()
{
    unsigned int *src = &_sidata;
    unsigned int *dst = &_sdata;

    while(dst < &_edata)
    {
        *dst++ = *src++;
    }

    dst = &_sbss;

    while(dst < &_ebss)
    {
        *dst++ = 0;
    }

    main();
}


extern int g_boot_001AAE34;
extern int g_boot_001AAE38;

extern void sub_103DA0(void);

void func_00103848(void)
{
    g_boot_001AAE34 = 0;
    g_boot_001AAE38 = 1;
    sub_103DA0();
}

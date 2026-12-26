extern int g_boot_00206350;

extern void func_00103F28(void);

void func_00103878(void)
{
    if (g_boot_00206350 & 0x20) {
        func_00103F28();
    }
}

/* SCUS_976.23 0x00104F90, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00104F90 (80 bytes linked). Recheck accesses and
 * their order before retrying.
 */

extern int g_boot_002979F0;
extern char g_boot_0020B7B0[];
extern char g_boot_00206110[];

void func_1037D8(void);
void func_115968(void *slot, void *first, void *third);

void *func_00104F90(void)
{
    if (g_boot_002979F0 == 0)
    {
        func_1037D8();
        func_115968(&g_boot_002979F0, &g_boot_0020B7B0, &g_boot_00206110);
    }
    return &g_boot_002979F0;
}

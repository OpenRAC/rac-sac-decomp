/* SCUS_976.23 0x001037D8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x001037D8 (64 bytes linked). Recheck accesses and
 * their order before retrying.
 */

extern int g_boot_00206110;
extern char g_boot_0020B5D8[];

extern void sub_115988(int *slot, void *descriptor);

int *func_001037D8(void)
{
    if (!g_boot_00206110) {
        sub_115988(&g_boot_00206110, g_boot_0020B5D8);
    }
    return &g_boot_00206110;
}

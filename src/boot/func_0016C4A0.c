/* func_0016C4A0 -- 64 bytes.
 *
 * A function of the boot executable at 0x0016C4A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00174D70 with the object D_001B8104 points to, the first argument
 * and whether the second is nonzero. Returns 78 without such an object.
 */

extern void *D_001B8104;

extern int func_00174D70(void *self, int value, int enabled);

int func_0016C4A0(int value, int flag)
{
    if (!D_001B8104)
        return 78;
    return func_00174D70(D_001B8104, value, flag != 0);
}

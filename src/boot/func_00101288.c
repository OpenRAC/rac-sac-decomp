/* func_00101288 -- 36 bytes.
 *
 * A function of the boot executable at 0x00101288; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destructor of an object whose members need no work. Bit 0 of the second
 * argument asks to free the object.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_$_t5Queue2Z14tHUDPROMQ_NODEUi8.c.
 */

extern void func_00115858(void *block);

void func_00101288(void *self, int flags) {
    if (flags & 1)
        func_00115858(self);
}

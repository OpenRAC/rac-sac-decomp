/* func_00100380 -- 44 bytes.
 *
 * A function of the boot executable at 0x00100380; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees the block whose address is in D_00206300 with func_00190D70 and
 * clears the pointer.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/MEM_DeinitializeMemory__Fv.c.
 */

extern void *D_00206300;
extern void func_00190D70(void *block);

void func_00100380(void) {
    func_00190D70(D_00206300);
    D_00206300 = 0;
}

/* func_0019EE90 -- 20 bytes.
 *
 * A function of the boot executable at 0x0019EE90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers the exception frame table of the program with its static record.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/sn_reg_frame.c.
 */

struct object;
extern void *D_001D1830[];
extern struct object D_00296D30;
extern void func_001182C8(void *begin, struct object *record);

void func_0019EE90(void)
{
    func_001182C8(D_001D1830, &D_00296D30);
}

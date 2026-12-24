/* func_L01_1507F8 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forward the operation to the existing handler. The materials are ignored.
 */

extern void func_L01_1507D8(int);

void func_L01_1507F8(int argument1, const void *materials)
{
    func_L01_1507D8(*(int *)(argument1 + 0x2c));
}

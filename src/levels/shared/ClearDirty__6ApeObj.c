/* ClearDirty__6ApeObj -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears bit 36 of the flag word of the object.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_04B4C0.c.
 */

void ClearDirty__6ApeObj(char *object)
{
    unsigned long long *flags = (unsigned long long *)(object + 0xA0);
    *flags &= ~(1ULL << 36);
}

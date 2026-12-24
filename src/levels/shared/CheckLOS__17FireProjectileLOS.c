/* CheckLOS__17FireProjectileLOS -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the operation to the existing handler.
 * Returns its result.
 */

extern int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(unsigned long long, unsigned long long, unsigned long long);

int CheckLOS__17FireProjectileLOS(int argument1)
{
    return BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b ((long)*(int *)(*(int *)(argument1 + 4) + 0x10), (long)(*(int *)(argument1 + 0xc) + 0x14), 0);
}

/* ZillaBot_GetRandomSmallAttack__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks one of the two small attacks at random.
 */

extern int rand(void);

int ZillaBot_GetRandomSmallAttack__Fv(void)
{
    return (rand() & 1) ? 3 : 2;
}

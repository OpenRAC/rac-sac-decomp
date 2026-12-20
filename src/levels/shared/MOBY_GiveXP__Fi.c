/* MOBY_GiveXP__Fi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the experience amount to the registered experience callback,
 * when one is set.
 */

extern void (*D_L01_00254FA4)(int xp);

void MOBY_GiveXP__Fi(int xp)
{
    if (D_L01_00254FA4) {
        D_L01_00254FA4(xp);
    }
}

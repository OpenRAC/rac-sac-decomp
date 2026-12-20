/* MAGNABOOTS_GetHit__FP7RATCHET -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In first-person mode forwards the hit; otherwise picks the hit reaction
 * from the current magnaboots mode.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0544E0.c.
 */
extern void FIRSTPERSON_GetHit__FP6PLAYER(void *o);

void MAGNABOOTS_GetHit__FP7RATCHET(char *self)
{
    int kind = *(unsigned short *)(self + 0xaba);
    unsigned long d;
    if (kind == 9) {
        FIRSTPERSON_GetHit__FP6PLAYER(self);
    } else {
        d = (kind - 2) & 0xFFFF;
        if (d < 2)
            *(int *)(self + 0xce0) = 8;
        else
            *(int *)(self + 0xce0) = 7;
    }
}

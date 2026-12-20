/* MAGNABOOTS_JumpSetPhase__FP7RATCHET -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the phase word of the Ratchet object is one, adds the three products
 * of two float vectors and, when the sum is negative, sets the phase to two.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_055C98.c.
 */
void MAGNABOOTS_JumpSetPhase__FP7RATCHET(char *ratchet) {
    if (*(int *)((char *)ratchet + 0xB08) == 1) {
        float *p = (float *)((char *)ratchet + 0xCD0);
        float *q = (float *)((char *)ratchet + 0x1EC);
        float f0 = p[0] * q[0];
        float f1 = p[1] * q[1];
        float f2 = p[2] * q[2];
        f0 = f0 + f1;
        f0 = f0 + f2;
        if (f0 < 0.0f) {
            *(int *)((char *)ratchet + 0xB08) = 2;
        }
    }
}

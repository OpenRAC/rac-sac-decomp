/* RATCHET_IsJumping__FP7RATCHET -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when bit 54 of the flags is set, or in state 29 when the previous
 * state is 3.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_04BEA8.c.
 */

int RATCHET_IsJumping__FP7RATCHET(char *object)
{
    if ((*(unsigned long long *)(object + 0x260) & 0x40000000000000ULL) != 0)
        return 1;
    if (*(short *)(object + 0xAB4) == 29)
        return *(unsigned short *)(object + 0xABA) == 3;
    return 0;
}

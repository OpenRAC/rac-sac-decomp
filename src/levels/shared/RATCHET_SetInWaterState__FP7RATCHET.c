/* RATCHET_SetInWaterState__FP7RATCHET -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests state 26, sets bit 40 of the flags and turns the shadow of the
 * player off.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_03C4F8.c.
 */

extern unsigned char g_bRenderPlayerShadow;

void RATCHET_SetInWaterState__FP7RATCHET(char *record)
{
    *(unsigned short *)(record + 0xAB6) = 0x1A;
    *(unsigned long long *)(record + 0x260) |= 1ull << 40;
    g_bRenderPlayerShadow = 0;
}

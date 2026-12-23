/* GRINDRAIL_InitOnce__FP7RATCHET -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the grind rail block, its lock flag and the rail word of the player.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_057CB0.c.
 */

extern unsigned char g_grindrail[];
extern unsigned char g_grindrail_inGrindlock;

void GRINDRAIL_InitOnce__FP7RATCHET(char *item)
{
    *(int *)g_grindrail = 0;
    g_grindrail_inGrindlock = 0;
    g_grindrail[0x20] = 0;
    g_grindrail[0x21] = 0;
    *(int *)(item + 0xD64) = 0;
}

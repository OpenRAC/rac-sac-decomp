/* func_L01_039970 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the breakables' limit flag and sets their remaining count to the
 * largest value.
 */

typedef struct BreakableGlobals {
    char pad_000[0x150];
    int limited;                    /* 0x150 */
    int remaining;                  /* 0x154 */
} BreakableGlobals;

extern BreakableGlobals g_breakable;

void func_L01_039970(void)
{
    g_breakable.limited = 0;
    g_breakable.remaining = 0x7FFFFFFF;
}

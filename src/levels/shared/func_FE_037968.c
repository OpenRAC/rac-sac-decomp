/* func_FE_037968 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes over the screen that was asked for during pause mode as the current one and clears the
 * requests.
 */

typedef struct {
    char pad_00[0xC];
    int current;                            /* 0x0C */
    int next;                               /* 0x10 */
    int previous;                           /* 0x14 */
    char pad_18;
    unsigned char skipPrevious;             /* 0x19 */
    char pad_1A[0xA];
    unsigned char rerouted;                 /* 0x24 */
    char pad_25[3];
    int reroute;                            /* 0x28 */
} PauseModeData;

extern PauseModeData g_PauseModeData;

void func_FE_037968(void)
{
    if (g_PauseModeData.rerouted) {
        if (g_PauseModeData.reroute != 0) {
            g_PauseModeData.next = g_PauseModeData.reroute;
        }
    } else if (g_PauseModeData.skipPrevious) {
        g_PauseModeData.skipPrevious = 0;
        g_PauseModeData.previous = 0;
    } else {
        g_PauseModeData.previous = g_PauseModeData.current;
    }
    g_PauseModeData.current = g_PauseModeData.next;
    g_PauseModeData.next = 0;
    g_PauseModeData.reroute = 0;
}

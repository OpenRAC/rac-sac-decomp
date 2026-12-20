/* SUBTITLE_Init__FPv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0DA6C8.c (commit 3470a58cb).
 */

typedef struct {
    int first;
    int second;
    int third;
    int *start;
    int *middle;
    int *end;
} State;

extern State g_Subtitles;
extern void *memset(void *, int, unsigned int);

void SUBTITLE_Init__FPv(const int *source)
{
    int *p;

    if (source == 0) {
        memset(&g_Subtitles, 0, 0x18);
    } else {
        g_Subtitles.first = source[0];
        g_Subtitles.second = source[1];
        g_Subtitles.third = source[2];
        p = (int *)(source + 3);
        g_Subtitles.start = p;
        p += g_Subtitles.first;
        g_Subtitles.middle = p;
        p += g_Subtitles.second;
        g_Subtitles.end = p;
    }
}

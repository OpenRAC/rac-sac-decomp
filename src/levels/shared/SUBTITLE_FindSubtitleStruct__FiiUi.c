/* SUBTITLE_FindSubtitleStruct__FiiUi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the subtitle range for an index pair and returns the last entry
 * whose start time is at or below the given time, or 0.
 * USA LEVEL_01.REL copy of the accepted FRONTEND.REL source src/levels/frontend/FRONTEND_014838.c
 * (FRONTEND.REL 0x014838), placed at 0x0DA740..+168.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0DA740.c.
 */

typedef struct {
    int first;          /* 0x00 */
    int second;         /* 0x04 */
    int third;          /* 0x08 */
    int *start;         /* 0x0C */
    int *middle;        /* 0x10 */
    int *end;           /* 0x14 */
} State;

struct Pair { int lo; int hi; };

extern State g_Subtitles;

int SUBTITLE_FindSubtitleStruct__FiiUi(int first, int second, unsigned int time)
{
    struct Pair *pair;
    struct Pair *range;
    int found;
    int low;
    int high;
    int base;
    if (first >= g_Subtitles.first - 1) return 0;
    pair = (struct Pair *)(first * 4 + (int)g_Subtitles.start);
    second += pair->lo;
    if (second >= pair->hi) return 0;
    range = (struct Pair *)(second * 4 + (int)g_Subtitles.middle);
    low = range->lo;
    high = range->hi;
    found = 0;
    if (low < high) {
        base = low * 8 + (int)g_Subtitles.end;
        if (*(int *)(base + 4) <= (int)time) {
            do {
                found = base;
                base = found + 8;
                low++;
                if (low >= range->hi) break;
            } while (*(int *)(base + 4) <= (int)time);
        }
    }
    return found;
}

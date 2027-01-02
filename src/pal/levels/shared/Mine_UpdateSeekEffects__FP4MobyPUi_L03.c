/* Mine_UpdateSeekEffects__FP4MobyPUi -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the frames of a seeking mine and swaps its colour between red and
 * yellow every sixth one.
 */

typedef struct Moby {
    char pad_00[0x6C];
    unsigned int color;             /* 0x6C */
} Moby;

void Mine_UpdateSeekEffects__FP4MobyPUi(Moby *moby, unsigned int *timer)
{
    ++*timer;
    if ((float)*timer == 6.0f) {
        if (moby->color == 0xFF00FFFF)
            moby->color = 0xFF0000FF;
        else
            moby->color = 0xFF00FFFF;
        *timer = 0;
    }
}

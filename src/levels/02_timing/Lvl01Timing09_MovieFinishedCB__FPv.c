/* Lvl01Timing09_MovieFinishedCB__FPv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Movie-finished callback: changes level (or map) when the level is already
 * completed, then marks the context's state byte at offset 0x45 as 7.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1902D8.c.
 */

extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);

typedef struct Lvl01TimingMovieCtx {
    char pad_00[0x45];
    unsigned char f_45;         /* 0x45 */
} Lvl01TimingMovieCtx;

void Lvl01Timing09_MovieFinishedCB__FPv(void *context)
{
    Lvl01TimingMovieCtx *ctx = (Lvl01TimingMovieCtx *)context;

    UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(3);
    ctx->f_45 = 7;
}

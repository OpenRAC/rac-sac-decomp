/* ArenaSpiderBotShot_DestoryAllShots__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every spider bot shot that is still in use.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x18];
} Moby;

extern Moby *D_L03_002951BC;      /* first moby of the pool */
extern Moby *D_L03_002951C0;      /* end of the pool */
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int now);

void ArenaSpiderBotShot_DestoryAllShots__Fv(void)
{
    Moby *moby;

    for (moby = D_L03_002951BC; moby != D_L03_002951C0; moby++) {
        if (moby->flags & 7)
            MOBY_DestroyMobyCompletely__FP4Mobyb(moby, 1);
    }
}

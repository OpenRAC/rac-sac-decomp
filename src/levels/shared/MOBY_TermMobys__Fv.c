/* MOBY_TermMobys__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every active object of the level, from the last to the first.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                 /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                        /* 0x44 */
    unsigned int mobyCount;             /* 0x48 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void MOBY_TermMobys__Fv(void)
{
    unsigned int i = G_UberBOG->mobyCount;

    while (i != 0) {
        Moby *moby;

        i--;
        moby = &G_UberBOG->mobys[i];
        if (moby->flags & 1) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
}

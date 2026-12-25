/* HenchBotShared_SetupBangles__FPUs -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks at random which accessories of a henchbot are visible. Every choice
 * has a chance of one in three.
 */

extern int rand(void);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group,
                                                 int visible);

static __inline__ int OneIn(int n)
{
    return rand() % n == 0;
}

void HenchBotShared_SetupBangles__FPUs(unsigned short *mask)
{
    int first = OneIn(3);
    int last;

    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 1, first);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 2, !first);
    if (OneIn(3)) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 5, 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 3, 0);
    } else {
        int other = OneIn(3);

        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 5, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 3, other);
    }
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 4, OneIn(3));
    last = OneIn(3);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 6, last);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 7, !last);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 8, 0);
}

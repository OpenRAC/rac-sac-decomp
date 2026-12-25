/* NightWatchmanRoot_PreUpdate__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the spotlight position when bit 0 of the flags of the object at 0x48
 * is set.
 */

typedef struct Sub {
    char pad_00[0x18];
    unsigned short flags;                   /* 0x18 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                               /* 0x48 */
} Moby;

extern void NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(Moby *moby);

void NightWatchmanRoot_PreUpdate__FP4Moby(Moby *moby)
{
    if (moby->sub->flags & 1)
        NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(moby);
}

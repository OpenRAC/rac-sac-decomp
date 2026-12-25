/* BackgroundPersonSimpleMoby_Destroy__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the simple background persons of a moby's group and marks the moby as
 * having none.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char group;                    /* 0x46 */
} Moby;

extern void BackgroundPersonSimple_Clear__Fi(int group);

void BackgroundPersonSimpleMoby_Destroy__FP4Moby(Moby *moby)
{
    BackgroundPersonSimple_Clear__Fi(moby->group);
    moby->mode = 0;
}

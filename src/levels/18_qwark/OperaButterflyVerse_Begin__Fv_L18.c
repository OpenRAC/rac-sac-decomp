/* OperaButterflyVerse_Begin__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the butterfly verse: puts its moby in the active mode and clears the
 * word at 0x70, whose meaning is not known.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    int unk_70;                     /* 0x70 */
} Moby;

typedef struct ButterflyVerse {
    Moby *moby;                     /* 0x00 */
} ButterflyVerse;

extern ButterflyVerse D_L18_002141F0;

void OperaButterflyVerse_Begin__Fv(void)
{
    D_L18_002141F0.moby->mode = 1;
    D_L18_002141F0.moby->unk_70 = 0;
}

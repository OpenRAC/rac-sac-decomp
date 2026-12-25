/* LEVEL_CloneMoby__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clones a moby of the level by its index in the moby table.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern Moby *LEVEL_CloneMoby__FUi(unsigned int index);

Moby *LEVEL_CloneMoby__FP4Moby(Moby *moby)
{
    return LEVEL_CloneMoby__FUi(moby - G_UberBOG->mobys);
}

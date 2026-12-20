/* MOBY_FindMoby__FUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the scene's moby array for the moby whose id matches and returns it,
 * or null when no moby has that id.
 */

struct Moby {
    char pad_00[0x5C];
    unsigned int uid;            /* 0x5C */
    char pad_60[0x20];
};

struct Scene {
    char pad_00[0x44];
    struct Moby *mobys;          /* 0x44 */
    int mobyCount;               /* 0x48 */
};

extern struct Scene *G_UberBOG;

struct Moby *MOBY_FindMoby__FUi(unsigned int uid)
{
    struct Moby *moby = G_UberBOG->mobys;
    struct Moby *end = moby + G_UberBOG->mobyCount;

    for (; moby != end; moby++) {
        if (moby->uid == uid) {
            return moby;
        }
    }
    return 0;
}

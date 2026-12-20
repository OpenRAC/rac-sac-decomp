/* BreakableBuilding_FixLinks__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the four shrub links stored in this object's link table.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ThrowTieTether_FixLinks__FP4Moby.c.
 */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
};

extern int MOBY_InitShrubLink__FP9ShrubLink(void *link);

void BreakableBuilding_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *linkAddress;
    unsigned int index;

    index = 0;
    linkAddress = object->linkData;
    do {
        MOBY_InitShrubLink__FP9ShrubLink(linkAddress);
        index = index + 1;
        linkAddress = linkAddress + 4;
    } while (index < 4);
}

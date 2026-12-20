/* Lvl04GondolaWallPusher_FixLinks__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the four trigger links stored in this object's link table.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ThrowTieTether_FixLinks__FP4Moby.c.
 */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitTriggerLink__FP11TriggerLink(void *link);

void Lvl04GondolaWallPusher_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *linkAddress;
    unsigned int index;

    index = 0;
    linkAddress = object->linkData;
    do {
        MOBY_InitTriggerLink__FP11TriggerLink(linkAddress);
        index = index + 1;
        linkAddress = linkAddress + 4;
    } while (index < 4);
    return;
}

/* TieBillboarder_FixLinks__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the tie links stored by this object, stepping through the
 * link slots four bytes at a time.
 */

struct Moby {
    unsigned char pad_00[0x54];
    unsigned char *linkData;    /* 0x54 */
};

extern void MOBY_InitTieLink__FP7TieLink(unsigned char *link);

void TieBillboarder_FixLinks__FP4Moby(struct Moby *object)
{
    int linkIndex;
    unsigned char *linkAddress;

    linkIndex = 5;
    linkAddress = object->linkData;
    do {
        MOBY_InitTieLink__FP7TieLink(linkAddress);
        linkIndex = linkIndex - 1;
        linkAddress = linkAddress + 4;
    } while (linkIndex >= 0);
}

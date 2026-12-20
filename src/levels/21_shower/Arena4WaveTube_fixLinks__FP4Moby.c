/* Arena4WaveTube_fixLinks__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two tie links of this object's link block, the second
 * entry first offset by four bytes, then the block itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AmmoTeleporter_FixLinks__FP4Moby.c.
 */

struct Moby;

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

extern void MOBY_InitTieLink__FP7TieLink(unsigned char *link);

void Arena4WaveTube_fixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitTieLink__FP7TieLink(links + 0x4);
    MOBY_InitTieLink__FP7TieLink(links);
}

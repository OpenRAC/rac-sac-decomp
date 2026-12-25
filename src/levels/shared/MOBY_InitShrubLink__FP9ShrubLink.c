/* MOBY_InitShrubLink__FP9ShrubLink -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the shrub offset stored in a link into an address inside the level data.
 * Returns 0 when the link is empty.
 */

typedef struct ShrubLink {
    unsigned int shrub; /* 0x00, offset in the level data, then address */
} ShrubLink;

extern unsigned int G_bogDataTop;

int MOBY_InitShrubLink__FP9ShrubLink(ShrubLink *link)
{
    if (link->shrub == 0) {
        return 0;
    }
    link->shrub = G_bogDataTop + link->shrub;
    return 1;
}

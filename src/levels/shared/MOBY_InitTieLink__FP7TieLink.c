/* MOBY_InitTieLink__FP7TieLink -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the tie offset stored in a link into an address inside the level data.
 * Returns 0 when the link is empty.
 */

typedef struct TieLink {
    unsigned int tie; /* 0x00, offset in the level data, then address */
} TieLink;

extern unsigned int G_bogDataTop;

int MOBY_InitTieLink__FP7TieLink(TieLink *link)
{
    if (link->tie == 0) {
        return 0;
    }
    link->tie = G_bogDataTop + link->tie;
    return 1;
}

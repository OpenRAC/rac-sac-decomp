/* MOBY_InitCurveLink__FP9CurveLink -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the curve offset stored in a link into an address inside the level data.
 * Returns 0 when the link is empty.
 */

typedef struct CurveLink {
    unsigned int curve; /* 0x00, offset in the level data, then address */
} CurveLink;

extern unsigned int G_bogDataTop;

int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link)
{
    if (link->curve == 0) {
        return 0;
    }
    link->curve = G_bogDataTop + link->curve;
    return 1;
}

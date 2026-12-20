/* CorrectEndianCurveLink__FR9CurveLink -- 96 bytes. LEVEL1.REL 0x072728 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: steering (uninitialised local with no-op masks); two
 * stacked headers; type name MobyLink used for CurveLink: two stacked /
 * *... * / headers; struct MobyLink used in a CurveLink function; same
 * swapped &= ~mask pattern. Without it: first difference at body byte 0x18,
 * 16 word(s) differ; object.text is 88 bytes, the body is 96.
 *
 * Adapted from OpenRAC/rac-sac-decomp
 * nonmatching/levels/CorrectEndianMobyLink__FR8MobyLink.c, the same routine.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct MobyLink {
    int handle; /* 0x0 */
};

void CorrectEndianCurveLink__FR9CurveLink(struct MobyLink *link)
{
    unsigned char *bytes = (unsigned char *)link;
    int swapped;

    swapped &= ~0xFF000000;
    swapped |= bytes[0] << 24;
    swapped &= ~0x00FF0000;
    swapped |= bytes[1] << 16;
    swapped &= ~0x0000FF00;
    swapped |= bytes[2] << 8;
    swapped &= ~0x000000FF;
    swapped |= bytes[3];
    link->handle = swapped;
}

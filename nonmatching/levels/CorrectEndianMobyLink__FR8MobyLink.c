/* CorrectEndianMobyLink__FR8MobyLink -- 96 bytes. LEVEL1.REL 0x072218 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: steering: uninitialised local with no-op masks; (header
 * text also admits it):: int swapped; swapped &= ~0xFF000000; swapped |=
 * bytes[0] << 24;... read-modify-write of a never-initialised local.
 * Without it: first difference at body byte 0x18, 16 word(s) differ;
 * object.text is 88 bytes, the body is 96.
 *
 * Reverses the byte order of a moby link word in place, building the result
 * one byte lane at a time in a local word that is never initialised.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct MobyLink {
    int handle; /* 0x0 */
};

void CorrectEndianMobyLink__FR8MobyLink(struct MobyLink *link)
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

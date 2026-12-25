/* MOBY_InitMobyLink__FP8MobyLinkb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the moby offset stored in a link into the address of the moby.
 * A moby without a type, or one without its first flag when that flag is
 * required, empties the link. Returns whether the link holds a moby.
 */

typedef struct Moby {
    char pad_00[0x40];
    void *type;         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct MobyLink {
    Moby *moby; /* 0x00, offset in the level data, then address */
} MobyLink;

extern unsigned int G_bogDataTop;

int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int needFlag)
{
    Moby *moby;

    if (link->moby == 0) {
        return 0;
    }
    moby = (Moby *)(G_bogDataTop + (unsigned int)link->moby);
    if (moby->type == 0) {
        link->moby = 0;
        return 0;
    }
    if (needFlag && !(moby->flags & 1)) {
        link->moby = 0;
        return 0;
    }
    link->moby = moby;
    return 1;
}

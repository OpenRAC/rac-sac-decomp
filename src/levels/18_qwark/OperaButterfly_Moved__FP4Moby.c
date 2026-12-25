/* OperaButterfly_Moved__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the world grid entry of a butterfly that moved and marks the entry.
 */

typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[0xA];
} WorldGridTransientLink;

typedef struct ButterflyContent {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
} ButterflyContent;

typedef struct Moby {
    char pad_00[0x58];
    ButterflyContent *content;      /* 0x58 */
} Moby;

extern void OperaShared_Moved__FP4Moby(Moby *self);

static __inline__ void AddLinkFlags(WorldGridTransientLink *link, int flags)
{
    link->flags |= flags;
}

void OperaButterfly_Moved__FP4Moby(Moby *self)
{
    ButterflyContent *content = self->content;

    OperaShared_Moved__FP4Moby(self);
    AddLinkFlags(&content->link, 0x400);
}

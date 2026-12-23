/* SentryTurret02_SetCollidable__FP4Mobyb -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the collision of a sentry turret's world grid entry on or off.
 */

typedef struct WorldGridEntry {
    char pad_00[8];
    unsigned short flags;           /* 0x08 */
    char pad_0A[6];
} WorldGridEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    WorldGridEntry *entries;        /* 0x64 */
} WorldGrid;

/* A moby's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct SentryTurret02Content {
    char pad_00[8];
    WorldGridIntersectResult link;  /* 0x08 */
} SentryTurret02Content;

typedef struct Moby {
    char pad_00[0x58];
    SentryTurret02Content *content; /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];

static __inline__ WorldGridEntry *EntryAt(WorldGridEntry *entries, unsigned int index)
{
    return &entries[index];
}

static __inline__ void EnableLink(WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WorldGridEntry *entries = G_dynaGrid[link->grid].entries;

        if (entries != 0)
            EntryAt(entries, link->index)->flags &= ~8;
    }
}

static __inline__ void DisableLink(WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WorldGridEntry *entries = G_dynaGrid[link->grid].entries;

        if (entries != 0)
            EntryAt(entries, link->index)->flags |= 8;
    }
}

void SentryTurret02_SetCollidable__FP4Mobyb(Moby *self, int collidable)
{
    SentryTurret02Content *content = self->content;

    if (collidable)
        EnableLink(&content->link);
    else
        DisableLink(&content->link);
}

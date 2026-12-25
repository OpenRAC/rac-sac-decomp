/* EnemyDropship_Ignore__FP4Mobyb -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks both grid links of the dropship as ignored, or clears the mark.
 */

typedef struct TransientLink {
    struct TransientLink *next;             /* 0x00 */
    char pad_04[8];
    unsigned short flags;                   /* 0x0C */
    unsigned char kind;                     /* 0x0E */
    struct Moby *owner;                     /* 0x10 */
    struct TransientLink *previous;         /* 0x14 */
} TransientLink;

typedef struct EnemyDropship {
    TransientLink links[2];                 /* 0x000 */
    char pad_030[0x174];
    float speed;                            /* 0x1A4 */
    int field_1A8;                          /* 0x1A8 */
    unsigned int sound;                     /* 0x1AC */
} EnemyDropship;

typedef struct Moby {
    char pad_00[0x58];
    EnemyDropship *state;                   /* 0x58 */
} Moby;

static __inline__ void SetFlags(TransientLink *link, int flags)
{
    link->flags |= flags;
}

static __inline__ void ClearFlags(TransientLink *link, int flags)
{
    link->flags &= ~flags;
}

void EnemyDropship_Ignore__FP4Mobyb(Moby *self, int ignore)
{
    EnemyDropship *ship = self->state;

    if (ignore) {
        SetFlags(&ship->links[0], 8);
        SetFlags(&ship->links[1], 8);
    } else {
        ClearFlags(&ship->links[0], 8);
        ClearFlags(&ship->links[1], 8);
    }
}

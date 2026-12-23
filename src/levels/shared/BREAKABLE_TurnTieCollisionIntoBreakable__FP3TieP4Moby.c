/* BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the collision of a tie over to its breakable moby and updates the
 * flags of its entry in the dynamic grid.
 */

typedef struct GridNode {
    char pad_00[0x08];
    unsigned short flags;   /* 0x08 */
    char pad_0A[0x06];
} GridNode;

typedef struct WorldGrid {
    char pad_00[0x64];
    GridNode *nodes;        /* 0x64 */
} WorldGrid;

typedef struct GridLink {
    unsigned short index;   /* 0x00 */
    unsigned char ownerType; /* 0x02 */
    unsigned char grid;     /* 0x03 */
    void *owner;            /* 0x04 */
} GridLink;

typedef struct Tie {
    char pad_00[0x54];
    GridLink link;          /* 0x54 */
    char pad_5C[0x05];
    unsigned char flags;    /* 0x61 */
} Tie;

extern WorldGrid G_dynaGrid[];

static __inline__ void SetGridFlags(GridLink *link, unsigned short flags)
{
    if (link->index != 0xFFFF) {
        GridNode *nodes = G_dynaGrid[link->grid].nodes;

        if (nodes != 0) {
            GridNode *node = &nodes[link->index];

            node->flags = flags;
        }
    }
}

void BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby(Tie *tie, void *moby)
{
    int flags = (((~tie->flags & 1) << 5 | 0x4202) & 0x220) | 0x701;

    tie->link.ownerType = 2;
    tie->link.owner = moby;
    SetGridFlags(&tie->link, flags);
}

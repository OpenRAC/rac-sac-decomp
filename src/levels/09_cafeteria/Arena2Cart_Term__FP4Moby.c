/* Arena2Cart_Term__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the cart out of the dynamic grid when it was added to it.
 */

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char pool;             /* 0x0F */
    void *owner;                    /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct Arena2CartContent {
    int unk_00;                     /* 0x00 */
    const void *vtable;             /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    int unk_20;                     /* 0x20 */
    unsigned char inGrid;           /* 0x24 */
} Arena2CartContent;

typedef struct Moby {
    char pad_00[0x58];
    Arena2CartContent *content;     /* 0x58 */
} Moby;

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void Arena2Cart_Term__FP4Moby(Moby *self)
{
    Arena2CartContent *content = self->content;

    if (content->inGrid) {
        Unlink(&content->link);
        content->inGrid = 0;
    }
}

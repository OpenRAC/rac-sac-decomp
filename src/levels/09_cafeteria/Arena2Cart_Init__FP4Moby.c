/* Arena2Cart_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the content of the cart and prepares its link for the dynamic grid.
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
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    Arena2CartContent *content;     /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x78 - 0x68];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int group : 4;
    unsigned int unk_7A : 12;
} Moby;

extern const char _vt$17Arena2CartContent[];

static __inline__ Arena2CartContent *Construct(Arena2CartContent *content)
{
    if (content != 0) {
        content->vtable = _vt$17Arena2CartContent;
    }
    return content;
}

static __inline__ void InitLink(WorldGridTransientLink *link, void *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

int Arena2Cart_Init__FP4Moby(Moby *self)
{
    Arena2CartContent *content = Construct(self->content);

    self->flags |= 0x1030;
    self->mode = 1;
    self->group = 2;
    content->inGrid = 0;
    content->unk_20 = 0;
    InitLink(&content->link, self);
    return 1;
}

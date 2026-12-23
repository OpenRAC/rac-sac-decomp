/* StickyBomb_Init__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the bomb's content, clears its link and registers the bomb with
 * the vehicle section.
 */

typedef struct BombLink {
    int f0;                         /* 0x0 */
    int f4;                         /* 0x4 */
    int f8;                         /* 0x8 */
} BombLink;

typedef struct StickyBombContent {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
    struct Moby *moby;              /* 0x0C */
    BombLink link;                  /* 0x10 */
} StickyBombContent;

typedef struct Moby {
    char pad_00[0x58];
    StickyBombContent *content;     /* 0x58 */
    char pad_5C[0x14];
    float unk_70;                   /* 0x70 */
} Moby;

extern const char _vt$17StickyBombContent[];
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

static __inline__ StickyBombContent *Construct(StickyBombContent *self)
{
    if (self != 0) {
        self->f0 = 0;
        self->f4 = 0;
        self->vtbl = _vt$17StickyBombContent;
    }
    return self;
}

static __inline__ void ClearLink(BombLink *link)
{
    link->f0 = 0;
    link->f4 = 0;
    link->f8 = 0;
}

int StickyBomb_Init__FP4Moby(Moby *self)
{
    StickyBombContent *content = Construct(self->content);

    ClearLink(&content->link);
    content->moby = self;
    self->unk_70 = 8.0f;
    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    return 1;
}

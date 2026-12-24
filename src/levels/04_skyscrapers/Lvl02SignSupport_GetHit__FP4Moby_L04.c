/* Lvl02SignSupport_GetHit__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the support the first time it is hit: turns its flags and colour over to the
 * broken look and updates the attributes of its entry in the dynamic grid.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct CollisionForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} CollisionForm;

typedef struct MobyType {
    char pad_00[0x4];
    CollisionForm *forms;           /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct GridLink *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct GridLink {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
} GridLink;

typedef struct GridEntry {
    char pad_00[0x8];
    unsigned short attributes;      /* 0x08 */
    char pad_0A[0x6];
} GridEntry;

typedef struct WorldGrid {
    char pad_00[0x64];
    GridEntry *entries;             /* 0x64 */
} WorldGrid;

extern WorldGrid G_dynaGrid[];

static __inline__ GridEntry *At(GridEntry *entries, int index)
{
    return &entries[index];
}

static __inline__ void UpdateAttributes(const GridLink *link, unsigned int attributes)
{
    if (link->index != 0xFFFF) {
        GridEntry *entries = G_dynaGrid[link->grid].entries;

        if (entries != 0) {
            At(entries, link->index)->attributes = attributes;
        }
    }
}

/* Works out the grid attributes from the object's flags and form. */
static __inline__ unsigned int GetAttributes(const Moby *self)
{
    const CollisionForm *form = &self->type->forms[self->form];
    unsigned int base = self->flags & 0x1420;
    unsigned int open = base | 1;
    unsigned int closed = base | 0x81;
    unsigned int attributes = form->unk_0C != 0 ? closed : open;
    int solid;

    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    solid = (self->flags >> 3) & 1;
    if (solid != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

void Lvl02SignSupport_GetHit__FP4Moby(Moby *self)
{
    GridLink *link = self->state;

    if (self->mode != 1) {
        self->flags |= 0x410;
        self->color = 0xFF2222FF;
        UpdateAttributes(link, GetAttributes(self));
        self->mode = 1;
    }
}

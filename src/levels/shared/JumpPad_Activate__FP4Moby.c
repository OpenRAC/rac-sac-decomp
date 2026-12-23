/* JumpPad_Activate__FP4Moby -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches a jump pad on. A pad in mode 2 only changes mode and colour; one
 * that is off is shown again, its link record is initialised and it is added
 * to the near or far dynamic grid with the flags of its form.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm; /* 0x34 */

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;
} MobyType;

typedef struct Moby Moby;

typedef struct {
    unsigned short unk_00;
    unsigned char unk_02;
    unsigned char gridIndex; /* 0x03 */
    Moby *owner;             /* 0x04 */
} GridLink;

struct Moby {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    GridLink *state;    /* 0x58 */
    char pad_5C[8];
    int flags;          /* 0x64 */
    char pad_68[4];
    unsigned int color; /* 0x6C */
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern unsigned int D_L04_0028A3B4;
extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddToGrid(GridLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int index)
{
    link->gridIndex = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void JumpPad_Activate__FP4Moby(Moby *self)
{
    if (self->mode == 2) {
        self->mode = 1;
        self->color = D_L04_0028A3B4;
    } else if (self->mode != 1) {
        GridLink *link = self->state;
        MobyForm *form;
        VEC3 min;
        VEC3 max;
        unsigned int attributes;
        int bit;

        self->mode = 1;
        self->flags &= ~0x20;
        link->unk_02 = 2;
        link->unk_00 = 0xFFFF;
        link->owner = self;
        form = &self->type->forms[self->form];
        attributes = (self->flags & 0x1420) | 1;
        if (form->unk_0C != 0) {
            attributes |= 0x80;
        }
        if (form->unk_10 != 0) {
            attributes |= 0x100;
        }
        if (form->unk_14 != 0) {
            attributes |= 0x200;
        }
        if (self->type->unk_4B == 1) {
            attributes |= 0x800;
        }
        bit = ((unsigned int)self->flags >> 3) & 1;
        if (bit != 0) {
            attributes |= 0x400;
        }
        if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
            AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
        }
    }
}

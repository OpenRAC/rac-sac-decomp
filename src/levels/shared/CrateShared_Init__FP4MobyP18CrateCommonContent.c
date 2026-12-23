/* CrateShared_Init__FP4MobyP18CrateCommonContent -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what all crates share: collision, draw and update distances, and a place
 * in the dynamic grid.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct CrateCommonContent {
    WorldGridTransientLink link;    /* 0x00 */
} CrateCommonContent;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[4];
    VEC3 up;                        /* 0x10 */
    char pad_1C[4];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_CrateCollScale;

extern void CrateShared_Register__Fv(void);
extern void CrateShared_HackCrateCollision__FP8MobyForm(MobyForm *form);
extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *scale, const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ unsigned int GetGridFlags(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int flags = base | 0x81;

    base |= 1;
    if (form->solidMesh == 0) {
        flags = base;
    }
    if (form->blocksPlayer != 0) {
        flags |= 0x100;
    }
    if (form->blocksCamera != 0) {
        flags |= 0x200;
    }
    if (moby->type->category == 1) {
        flags |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes)
{
    link->grid = 0;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[0], link, min, max, attributes);
}

/* Half size of the axis-aligned box around a crate with the given axes. */
static __inline__ void GetExtent(VEC3 *out, const VEC3 *right, const VEC3 *up, const VEC3 *forward)
{
    GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(out, &G_CrateCollScale, right, up, forward);
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

void CrateShared_Init__FP4MobyP18CrateCommonContent(Moby *self, CrateCommonContent *content)
{
    VEC3 min;
    VEC3 max;
    VEC3 half;
    VEC3 centre;

    CrateShared_Register__Fv();
    CrateShared_HackCrateCollision__FP8MobyForm(&self->type->forms[self->form]);
    self->drawDistance = 0x40;
    self->updateDistance = 0x40;
    InitLink(&content->link, self);
    GetExtent(&half, &self->right, &self->up, &self->forward);
    AddScaled(&centre, &self->pos, &self->up, -0.5f);
    Sub(&min, &centre, &half);
    Add(&max, &centre, &half);
    InsertLink(&content->link, &min, &max, GetGridFlags(self));
}

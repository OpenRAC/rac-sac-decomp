/* Lvl02Sign_Init__FP4Moby -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the sign to the near or far dynamic grid with the attributes of its form,
 * resets its state and snaps it down at once when its door is already open.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh; /* 0x0C */
    int blocksPlayer; /* 0x10 */
    int blocksCamera; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct SignState {
    unsigned short cell; /* 0x00 */
    unsigned char kind; /* 0x02 */
    unsigned char grid; /* 0x03 */
    Moby *moby; /* 0x04 */
    char pad_08[0x8];
    float length; /* 0x10 */
    int unk_14; /* 0x14 */
    int unk_18; /* 0x18 */
    int unk_1C; /* 0x1C */
} SignState;

struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    SignState *state; /* 0x58 */
    unsigned int door; /* 0x5C */
    char pad_60[0x4];
    unsigned int flags; /* 0x64 */
    char pad_68[0x4];
    unsigned int color; /* 0x6C */
    char pad_70[0x7];
    unsigned char updateDistance; /* 0x77 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, SignState *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern float sqrtf(float x);
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int id);
extern void Lvl02Sign_SnapDown__FP4Moby(Moby *self);

static __inline__ void AddToGrid(SignState *link, VEC4 *min, VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int Lvl02Sign_Init__FP4Moby(Moby *self)
{
    SignState *state;
    MobyForm *form;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    int hidden;

    state = self->state;
    state->kind = 2;
    state->cell = 0xFFFF;
    state->moby = self;
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->solidMesh != 0)
        attributes |= 0x80;
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (self->type->category == 1)
        attributes |= 0x800;
    hidden = (self->flags >> 3) & 1;
    if (hidden != 0)
        attributes |= 0x400;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self))
        AddToGrid(state, &min, &max, attributes, IsLarge(&min, &max));
    state->length = Length(&self->matrix.forward);
    state->unk_14 = 0;
    state->unk_18 = 0;
    state->unk_1C = 0;
    self->updateDistance = 50;
    if (GLOBALVARS_IsDoorOpen__FUi(self->door))
        Lvl02Sign_SnapDown__FP4Moby(self);
    self->flags |= 0x800000;
    self->color = 0xFFFFFFFF;
    return 1;
}

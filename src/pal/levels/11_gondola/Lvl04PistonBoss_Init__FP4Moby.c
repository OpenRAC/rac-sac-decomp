/* Lvl04PistonBoss_Init__FP4Moby -- 1688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the piston boss: works out the end points of its two halves along its curve,
 * remembers their starting matrices, turns its timings into per-frame rates and enters
 * it into the dynamic collision grid.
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
    VEC4 forward; /* 0x10 */
    VEC4 up; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C; /* 0x0C */
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind; /* 0x0E */
    unsigned char grid; /* 0x0F */
    const struct Moby *owner; /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points; /* 0x04 */
    char pad_08[0xC];
    unsigned char numPoints; /* 0x14 */
} Curve;

typedef struct PistonBossParams {
    float halfGap; /* 0x00 */
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float field_0C; /* 0x0C */
    float field_10; /* 0x10 */
    float field_14; /* 0x14 */
    float field_18; /* 0x18 */
    float field_1C; /* 0x1C */
    struct Moby *other; /* 0x20 */
    Curve *curve; /* 0x24 */
    float field_28; /* 0x28 */
    char pad_2C[0x1C];
    void *trigger; /* 0x48 */
} PistonBossParams;

typedef struct PistonBossState {
    WorldGridTransientLink link; /* 0x00 */
    MATRIX4 start; /* 0x18 */
    MATRIX4 otherStart; /* 0x58 */
    VEC3 center; /* 0x98 */
    VEC3 lowStart; /* 0xA4 */
    VEC3 highStart; /* 0xB0 */
    VEC3 lowEnd; /* 0xBC */
    VEC3 highEnd; /* 0xC8 */
    int field_D4; /* 0xD4 */
    int field_D8; /* 0xD8 */
    int field_DC; /* 0xDC */
    float field_E0; /* 0xE0 */
    float upLength; /* 0xE4 */
    int field_E8; /* 0xE8 */
    unsigned char field_EC; /* 0xEC */
    unsigned char field_ED; /* 0xED */
    unsigned int extraAttributes; /* 0xF0 */
} PistonBossState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0xF];
    PistonBossParams *params; /* 0x54 */
    PistonBossState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->field_0C == 0) {
        attributes = plain;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

int Lvl04PistonBoss_Init__FP4Moby(Moby *self)
{
    PistonBossParams *params = self->params;
    PistonBossState *state = self->state;
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    self->drawDistance = 30;
    self->updateDistance = 30;
    self->flags |= 0x1400;
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);

    if (params->curve != 0) {
        unsigned char last;

        Copy(&state->center, (const VEC3 *)&params->curve->points[0]);
        AddScaled(&state->lowStart, (const VEC3 *)&params->curve->points[0], (const VEC3 *)&self->matrix.up, -params->halfGap);
        AddScaled(&state->highStart, (const VEC3 *)&params->curve->points[0], (const VEC3 *)&self->matrix.up, params->halfGap);
        last = params->curve->numPoints - 1;
        AddScaled(&state->lowEnd, (const VEC3 *)&params->curve->points[last], (const VEC3 *)&self->matrix.up, -params->halfGap);
        AddScaled(&state->highEnd, (const VEC3 *)&params->curve->points[last], (const VEC3 *)&self->matrix.up, params->halfGap);
    } else {
        Copy(&state->center, (const VEC3 *)&self->matrix.pos);
        AddScaled(&state->lowStart, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up, -params->halfGap);
        AddScaled(&state->highStart, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up, params->halfGap);
        Copy(&state->lowEnd, &state->lowStart);
        Copy(&state->highEnd, &state->highStart);
    }

    state->field_D4 = 0;
    state->field_EC = 0;
    state->field_DC = 0;
    state->field_D8 = 0;
    state->field_E8 = 0;
    CopyMatrix(&state->start, &self->matrix);
    Copy((VEC3 *)&self->matrix.pos, &state->lowStart);
    if (params->other != 0) {
        CopyMatrix(&state->otherStart, &params->other->matrix);
        Copy((VEC3 *)&params->other->matrix.pos, &state->highStart);
    }

    params->field_08 = 1.0f / (params->field_08 * 25.0f);
    params->field_0C = 1.0f / (params->field_0C * 25.0f);
    params->field_1C *= 25.0f;
    params->field_18 *= 25.0f;
    params->field_04 *= 25.0f;
    params->field_28 *= 1.0f / 25.0f;
    params->field_14 *= 25.0f;
    state->field_E0 = params->field_14 != 0.0f ? params->field_10 / params->field_14 : 0.0f;
    state->upLength = Length((const VEC3 *)&self->matrix.up);
    state->field_ED = 0;
    state->extraAttributes = self->matrix.up.y < 0.7f ? 0x40 : 0;

    InitLink(&state->link, self);
    attributes = GridAttributes(self) | state->extraAttributes;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(&state->link, &min, &max, attributes, IsLarge(&min, &max));
    }
    if (params->trigger != 0) {
        self->flags |= 0x20;
        params->other->flags |= 0x20;
    }
    return 1;
}

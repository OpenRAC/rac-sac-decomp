/* CrateHealthSpawned_Update__FP4Mobyf -- 900 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a spawned health crate its powerup, rests it on the floor or on the crate
 * below it, lets both fall when that support goes away, and refreshes the crate's
 * world grid entry while it moves.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[8];
    unsigned short flags;                       /* 0x0C */
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct CrateParams {
    Moby *below;                    /* 0x00 */
    char pad_04[0xC];
    Moby *powerup;                  /* 0x10 */
} CrateParams;

typedef struct CrateState {
    WorldGridTransientLink link;    /* 0x00 */
} CrateState;

struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[4];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[4];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CrateParams *params;            /* 0x54 */
    CrateState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern MobyType *g_pPowerupHealthType;
extern WorldGrid G_dynaGrid[];
extern const VEC3 G_CrateCollScale;
extern Moby *CrateShared_FindCrateDirectlyBelow__FP4Moby(Moby *self);
extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *out, int a, int b, int c);
extern void CrateShared_Fall__FP4MobyPf(Moby *self, float *distance);
extern void CrateShared_ResetFall__FP4Moby(Moby *self);
extern void CrateHealth_ResetWindows__FP4Moby(Moby *self);
extern Moby *PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(const MobyType *type, unsigned int id, const Moby *transform);
extern void PowerupHealth_SetParent__FP4MobyT0(Moby *self, Moby *parent);
extern void PowerupHealth_ParentMoved__FP4MobyP4VEC3(Moby *self, VEC3 *distance);
extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *scale, const VEC3 *right,
                                                 const VEC3 *forward, const VEC3 *up);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int CollisionAttributes(const Moby *self)
{
    const MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1 | (form->unk_0C != 0 ? 0x80 : 0);
    int bit;

    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    bit = (self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void RemoveLink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void MoveLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void VEC3_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC3_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC3_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Half size of the axis-aligned box around a crate with the given axes. */
static __inline__ void CrateExtent(VEC3 *out, const VEC3 *right, const VEC3 *forward, const VEC3 *up)
{
    GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(out, &G_CrateCollScale, right, forward, up);
}

/* Box around a crate, whose origin lies at its bottom. */
static __inline__ void CrateBounds(VEC3 *min, VEC3 *max, const Moby *self)
{
    VEC3 extent;
    VEC3 center;

    CrateExtent(&extent, &self->right, &self->forward, &self->up);
    VEC3_AddScaled(&center, &self->pos, &self->forward, -0.5f);
    VEC3_Sub(min, &center, &extent);
    VEC3_Add(max, &center, &extent);
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, const Moby *self)
{
    VEC3 min;
    VEC3 max;

    RemoveLink(link);
    CrateBounds(&min, &max, self);
    MoveLink(link, &min, &max, CollisionAttributes(self), 0);
}

static __inline__ int IsOnFloor(const VEC3 *pos)
{
    unsigned char result = GU_IsOnFloor__FPC4VEC3fPfbii(pos, 0.2f, 0, 1, 0x39, 0);

    return result;
}

void CrateHealthSpawned_Update__FP4Mobyf(Moby *self, float dt)
{
    CrateParams *params = self->params;
    CrateState *state;
    Moby *below;

    if (params->powerup == 0) {
        params->powerup = PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(g_pPowerupHealthType, 0, self);
        PowerupHealth_SetParent__FP4MobyT0(params->powerup, self);
    }
    state = self->state;
    below = params->below;
    if (self->mode == 0) {
        params->below = CrateShared_FindCrateDirectlyBelow__FP4Moby(self);
        state->link.flags |= 8;
        self->mode = (params->below != 0 || IsOnFloor(&self->pos)) ? 1 : 3;
        state->link.flags &= ~8;
    } else if (self->mode == 1) {
        if (below != 0) {
            if (below->flags & 6) {
                params->below = 0;
                self->mode = 3;
            } else if (below->mode == 3) {
                self->mode = 3;
            }
        }
    } else if (self->mode == 3) {
        VEC3 distance;

        if (below == 0) {
            CrateShared_Fall__FP4MobyPf(self, &distance.y);
            distance.x = distance.z = 0.0f;
            if (params->powerup != 0) {
                PowerupHealth_ParentMoved__FP4MobyP4VEC3(params->powerup, &distance);
            }
        } else if (!(below->flags & 1)) {
            params->below = 0;
        } else if (below->mode == 3) {
            distance.x = 0.0f;
            distance.z = 0.0f;
            distance.y = below->pos.y - self->pos.y + 1.0f;
            self->pos.y += distance.y;
            if (params->powerup != 0) {
                PowerupHealth_ParentMoved__FP4MobyP4VEC3(params->powerup, &distance);
            }
        } else {
            distance.x = 0.0f;
            distance.z = 0.0f;
            distance.y = below->pos.y - self->pos.y + 1.0f;
            self->pos.y += distance.y;
            self->mode = 1;
            CrateShared_ResetFall__FP4Moby(self);
            if (params->powerup != 0) {
                PowerupHealth_ParentMoved__FP4MobyP4VEC3(params->powerup, &distance);
            }
        }
        UpdateLink(&state->link, self);
    }
    CrateHealth_ResetWindows__FP4Moby(self);
}

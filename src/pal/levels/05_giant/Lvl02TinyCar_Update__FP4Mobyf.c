/* Lvl02TinyCar_Update__FP4Mobyf -- 1128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives the tiny car along its curve, turning it smoothly towards the next point,
 * and blows it up when the game target comes within four metres.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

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

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
    unsigned char point;            /* 0x04 */
} CurveLink;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;     /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                      /* 0x0E */
    unsigned char grid;                      /* 0x0F */
    const struct Moby *owner;                /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct CarState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned char curvePoint;       /* 0x18 */
} CarState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    CurveLink *params;              /* 0x54 */
    CarState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

extern SOUND_ASSET_HANDLE D_L05_00336BE8;
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int unk_4,
    float unk_5, float unk_6, float unk_7);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int unk_1, int unk_2, int unk_3);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve,
                                                      unsigned char *point, float speed,
                                                      int forward, VEC3 *direction,
                                                      float *distance, int stopAtEnd);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    RemoveTransient(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveTransient(link);
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void SubtractXZ(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ int IsNearly(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ void SetXZ(VEC4 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static __inline__ void NormalizeXZ(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 0.00000095367432f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void Lvl02TinyCar_Update__FP4Mobyf(Moby *self, float dt)
{
    CurveLink *params = self->params;
    CarState *state = self->state;
    const CurvePoint *target;
    VEC2 direction;

    if (DistanceSquaredXZ(&self->pos, GAMETARGET_GetTargetPos__Fv()) <= 16.0f) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L05_00336BE8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &self->pos);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&self->pos, params->curve, &state->curvePoint,
                                               14.0f * (1.0f / 50.0f), 1, 0, 0, 1);
    target = &params->curve->points[state->curvePoint];
    SubtractXZ(&direction, &target->pos, &self->pos);
    if ((unsigned char)IsNearly(direction.x, self->forward.x) &&
        (unsigned char)IsNearly(direction.z, self->forward.z)) {
        UpdateTransient(&state->link, GetCollisionAttributes(self));
    } else {
        SetXZ(&self->forward, (direction.x - self->forward.x) * 0.5f + self->forward.x,
              (direction.z - self->forward.z) * 0.5f + self->forward.z);
        NormalizeXZ(&self->forward);
        self->right.x = self->forward.z;
        self->right.z = -self->forward.x;
        UpdateTransient(&state->link, GetCollisionAttributes(self));
    }
}

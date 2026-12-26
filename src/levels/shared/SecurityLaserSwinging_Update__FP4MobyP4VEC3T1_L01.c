/* SecurityLaserSwinging_Update__FP4MobyP4VEC3T1 -- 1936 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings a security laser between its two angles, finds where its beam ends,
 * and tests the beam against the player; on a hit returns 1 with the point hit
 * and the direction of the beam.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX3 { VEC4 row[3]; } MATRIX3;

typedef struct MATRIX4 MATRIX4;
typedef struct MobyCollPrim MobyCollPrim;
typedef struct CollisionMesh CollisionMesh;
typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef void (*RenderCallback)(const DRAW_RenderContext *context, void *data);

typedef struct MobyCollision {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    const MobyCollision *collision; /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct SwingingParams *params;  /* 0x54 */
    struct SwingingState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float length;                   /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;     /* 0x00 */
    char pad_04[8];
    unsigned short flags;                    /* 0x0C */
    unsigned char kind;                      /* 0x0E */
    unsigned char grid;                      /* 0x0F */
    const Moby *owner;                       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct SecurityLaserBeam { char pad_00[0xC0]; } SecurityLaserBeam;

typedef struct SwingingParams {
    float height;                   /* 0x00 */
    char pad_04[0xC];
    float range;                    /* 0x10 */
    char pad_14[5];
    unsigned char hitsGround;       /* 0x19 */
} SwingingParams;

typedef struct SwingingState {
    const void *config;             /* 0x000 */
    SecurityLaserBeam beam;         /* 0x004 */
    VEC3 start;                     /* 0x0C4 */
    VEC3 end;                       /* 0x0D0 */
    char pad_DC[0x3C];
    WorldGridTransientLink link;    /* 0x118 */
    VEC3 origin;                    /* 0x130 */
    VEC3 direction;                 /* 0x13C */
    float angle;                    /* 0x148 */
    float fromAngle;                /* 0x14C */
    float toAngle;                  /* 0x150 */
    float rate;                     /* 0x154 */
    float time;                     /* 0x158 */
    char pad_15C[4];
    VEC3 normal;                    /* 0x160 */
    unsigned int sound;             /* 0x16C */
} SwingingState;

typedef struct PackedSurfaceInfo {
    unsigned short flags;           /* 0x00 */
    unsigned short field_02;        /* 0x02 */
} __attribute__((packed)) PackedSurfaceInfo;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int field_0C;                   /* 0x0C */
    const Moby *moby;               /* 0x10 */
    int kind;                       /* 0x14 */
    int field_18;                   /* 0x18 */
    int field_1C;                   /* 0x1C */
} CollSurfaceInfo;

typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;

extern WorldGrid G_dynaGrid[];
extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L01_003B0AA0;

extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    int attributes);
extern int COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(
    float *distance, VEC3 *normal, PackedSurfaceInfo *info, const VEC3 *start,
    const CollisionMesh *mesh);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *direction,
    float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
    float *distance, VEC3 *normal, const VEC3 *start, const VEC3 *direction, float length,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern void SecurityLaserSwinging_RenderCallback__FPC18DRAW_RenderContextPv(
    const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    RenderCallback callback, void *data, unsigned int layer);
extern void SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(
    SecurityLaserBeam *beam, const VEC3 *direction);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int arg4,
    float arg5, float arg6, float arg7);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

/* Cubic with the coefficients a, b, c and d. */
static __inline__ float Cubic(float a, float b, float c, float d, float t)
{
    float t2 = t * t;

    return t2 * a * t + t2 * b + t * c + d;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *start, const VEC3 *direction, float t)
{
    out->x = start->x + direction->x * t;
    out->y = start->y + direction->y * t;
    out->z = start->z + direction->z * t;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *start, const VEC3 *direction, float t)
{
    float x = direction->x * t;
    float y = direction->y * t;
    float z = direction->z * t;

    out->x = start->x + x;
    out->y = start->y + y;
    out->z = start->z + z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 1.0f / 1048576.0f)) {
        float length = sqrtf(lengthSq);
        float inv = 1.0f / length;

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1;
    int seeThrough;

    if (form->solidMesh != 0)
        attributes |= 0x80;
    if (form->collision != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    seeThrough = (moby->flags >> 3) & 1;
    if (seeThrough != 0)
        attributes |= 0x400;
    return attributes;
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

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertLink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                  unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void MoveLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        Unlink(link);
}

static __inline__ unsigned char CollideRay(float *distance, VEC3 *normal, const VEC3 *start,
                                           const VEC3 *direction, float length, const Moby *moby)
{
    const MobyCollision *collision = moby->type->forms[moby->form].collision;

    return MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
        distance, normal, start, direction, length, collision->prims, collision->count,
        (const MATRIX4 *)moby);
}

/* Hides the linked moby from the ray tests, and shows it again. */
static __inline__ void HideLink(WorldGridTransientLink *link)
{
    link->flags |= 8;
}

static __inline__ void ShowLink(WorldGridTransientLink *link)
{
    link->flags &= ~8;
}

int SecurityLaserSwinging_Update__FP4MobyP4VEC3T1(Moby *self, VEC3 *point, VEC3 *direction)
{
    SwingingState *state = self->state;
    SwingingParams *params = self->params;
    WorldGridTransientLink *link = &state->link;
    MATRIX3 rotation;
    float angle;

    state->time += state->rate;
    angle = state->fromAngle + (state->toAngle - state->fromAngle)
        * Cubic(-2.0f, 3.0f, 0.0f, 0.0f, state->time);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->forward,
                                                 angle - state->angle);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&state->direction, &rotation, &state->direction);
    PointAlong((VEC3 *)&self->pos, &state->origin, (VEC3 *)&self->up, params->height);
    state->angle = angle;
    MoveLink(link, GetCollisionAttributes(self));

    if (state->time >= 1.0f) {
        float from = state->fromAngle;

        state->fromAngle = state->toAngle;
        state->toAngle = from;
        state->time = 0.0f;
    }

    if (self->mode == 1) {
        VEC3 groundNormal;
        PackedSurfaceInfo groundInfo;
        VEC3 beam;
        CollSurfaceInfo info;
        VEC3 normal;
        VEC3 middle;
        float distance;
        float playerDistance;
        int blocked;
        unsigned char hit;

        PointAlong(&state->start, (VEC3 *)&self->pos, (VEC3 *)&self->up, 0.15f);
        PointAlong(&state->end, &state->start, &state->direction, params->range);
        distance = params->range;
        if (params->hitsGround
            && COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(
                &distance, &groundNormal, &groundInfo, &state->end, G_pPrimaryCollisionMesh)
            && distance < params->range) {
            state->end.y = state->end.y - distance + 0.02f;
            CopyVector(&state->normal, &groundNormal);
        }
        Subtract(&beam, &state->end, &state->start);
        Normalize(&beam);

        HideLink(&state->link);
        blocked = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &self->length, &info, &state->start, &beam, params->range, 0x28, 0, 0, 0);
        ShowLink(&state->link);
        if (blocked) {
            self->length -= 0.02f;
            PointAlong(&state->end, &state->start, &beam, self->length);
            CopyVector(&state->normal, &info.normal);
        }
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            SecurityLaserSwinging_RenderCallback__FPC18DRAW_RenderContextPv, state, 0);
        if (blocked && info.kind == 2 && info.moby != 0 && info.moby->type != 0
            && info.moby->type->category == 1) {
            SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(&state->beam, 0);
        } else {
            Cross(&normal, &state->normal, (VEC3 *)&self->right);
            SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(&state->beam,
                                                                               &normal);
        }
        hit = CollideRay(&playerDistance, &normal, &state->start, &beam, self->length,
                         g_pActivePlayer->moby);
        if (hit) {
            PointAlong(point, &state->start, (VEC3 *)&self->up, playerDistance);
            CopyVector(direction, (VEC3 *)&self->up);
        }
        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            AddScaled(&middle, &state->start, (VEC3 *)&self->up, self->length * 0.5f);
            state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L01_003B0AA0, &middle, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        return hit;
    }
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = 0;
    }
    return 0;
}

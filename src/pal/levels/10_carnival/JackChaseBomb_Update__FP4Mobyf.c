/* JackChaseBomb_Update__FP4Mobyf -- 1604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a bomb: it rises out of sight, waits above a point near Clank while its reticle
 * is shown, then falls and explodes on the ground or on the player.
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

/* Collision primitives of a form. */
typedef struct FormCollision {
    unsigned char count;            /* 0x00 */
    const void *prims;              /* 0x04 */
} FormCollision;

typedef struct MobyForm {
    char pad_00[0xC];
    const void *solidMesh;          /* 0x0C */
    const FormCollision *blocksPlayer;  /* 0x10 */
    const void *blocksCamera;       /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct BombState {
    WorldGridTransientLink link;    /* 0x00 */
    struct Moby *owner;             /* 0x18 */
    const void *trigger;            /* 0x1C */
    VEC3 velocity;                  /* 0x20 */
    VEC3 reticlePos;                /* 0x2C */
    VEC3 reticleNormal;             /* 0x38 */
    float height;                   /* 0x44 */
    float innerAngle;               /* 0x48 */
    float outerAngle;               /* 0x4C */
    float spin;                     /* 0x50 */
} BombState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BombState *state;           /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int rand(void);
extern void JackChaseBomb_UpdateRotation__FP4Mobyf(Moby *moby, float angle);
extern void JackChaseBomb_ReticleUpdate__FP4Moby(Moby *moby);
extern void JackChaseBomb_Explode__FP4Moby(Moby *moby);
extern void Jack_RandomPointNearClank__FP4MobyP4VEC3PC7Trigger(Moby *moby, VEC3 *out,
                                                               const void *trigger);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, float length, int a, int b);
extern int MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *from, float length, const void *prims, int count, const Moby *matrix);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, Moby *matrix, float x, float y,
                                                              float z);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ float RandomAngle(float range, float first)
{
    return (float)rand() * 4.656612873077392578125e-10f * range + first;
}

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
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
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

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                         const VEC3 *max, unsigned int attributes, int grid)
{
    RemoveTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Enters the owner again after it moved. */
static __inline__ void MoveTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveTransient(link);
}

static __inline__ int CollideDown(float *hit, CollSurfaceInfo *info, const VEC3 *from)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        hit, info, from, from->y - G_dynaGrid[0].floorHeight, 0x29, 0);
}

static __inline__ int IsAbovePlayer(const VEC3 *pos, float length, const Moby *player)
{
    const FormCollision *collision = player->type->forms[player->form].blocksPlayer;

    return MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
        pos, length, collision->prims, collision->count, player);
}

/* Horizontal direction from one point to another. */
static __inline__ void SetDirectionXZ(VEC3 *out, const VEC3 *to, const VEC3 *from)
{
    float scale;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    scale = 1.0f / sqrtf(out->x * out->x + out->z * out->z);
    out->x = scale * out->x;
    out->z = scale * out->z;
}

void JackChaseBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    BombState *state = self->state;

    switch (self->mode) {
    case 0:
        JackChaseBomb_UpdateRotation__FP4Mobyf(self, state->spin);
        AddVec3((VEC3 *)&self->pos, &state->velocity);
        state->height += state->velocity.y;
        if (state->height >= 10.0f) {
            CollSurfaceInfo info;
            float hit;

            self->mode = 1;
            self->timer = 7.0f;
            self->flags |= 0x20;
            state->height = 0.0f;
            Jack_RandomPointNearClank__FP4MobyP4VEC3PC7Trigger(state->owner, &state->reticlePos,
                                                               state->trigger);
            CopyVec3((VEC3 *)&self->pos, &state->reticlePos);
            hit = 1.00000002e+30f;
            self->pos.y += 10.0f;
            if ((unsigned char)CollideDown(&hit, &info, (VEC3 *)&self->pos)) {
                state->height = hit;
                state->reticlePos.y = self->pos.y - hit;
                CopyVec3(&state->reticleNormal, &info.normal);
                AddTransient(&state->link, GetCollisionAttributes(self));
            } else {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    case 1:
        self->timer -= 1.0f;
        JackChaseBomb_ReticleUpdate__FP4Moby(self);
        if (self->timer <= 0.0f) {
            self->mode = 2;
            self->flags &= ~0x20;
            SetDirectionXZ((VEC3 *)&self->forward, (VEC3 *)&self->pos, (VEC3 *)&state->owner->pos);
            self->forward.y = 0.0f;
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->left, (VEC3 *)&self->up,
                                               (VEC3 *)&self->forward);
            JackChaseBomb_UpdateRotation__FP4Mobyf(self, RandomAngle(6.28318548f, -3.14159274f));
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self, 1.2f, 1.2f, 1.2f);
        }
        break;
    case 2: {
        float fall = 60.0f * (1.0f / 50.0f);

        if (IsAbovePlayer((VEC3 *)&self->pos, fall, g_pActivePlayer->moby)) {
            JackChaseBomb_Explode__FP4Moby(self);
        } else {
            JackChaseBomb_UpdateRotation__FP4Mobyf(self, state->spin);
            self->pos.y -= fall;
            state->height -= fall;
            JackChaseBomb_ReticleUpdate__FP4Moby(self);
            if (state->height <= 0.0f) {
                CopyVec3((VEC3 *)&self->pos, &state->reticlePos);
                JackChaseBomb_Explode__FP4Moby(self);
            } else {
                MoveTransient(&state->link, GetCollisionAttributes(self) | 0x1010);
            }
        }
        break;
    }
    }
}

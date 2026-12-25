/* DamLeak_Init__FP4Moby -- 1312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a leak of the dam up: enters it in the dynamic world grid, moves it to one
 * unit inside the wall behind it, turns it along the normal of the wall, restores
 * the state saved for it or takes a new save slot, and adds its health to the
 * total of all leaks.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    struct DamLeakParams *params;   /* 0x54 */
    struct DamLeakState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

/* A resting object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct DamLeakParams {
    Moby *target;                   /* 0x00 */
    float radius;                   /* 0x04 */
    Moby *unk_08;                   /* 0x08 */
} DamLeakParams;

typedef struct SoundHandle {
    unsigned int value;             /* 0x00 */
} SoundHandle;

typedef struct DamLeakState {
    WorldGridIntersectResult link;  /* 0x00 */
    float strength;                 /* 0x08 */
    float health;                   /* 0x0C */
    float size;                     /* 0x10 */
    Moby *plugger;                  /* 0x14 */
    Moby *plugClaim;                /* 0x18 */
    SoundHandle sound;              /* 0x1C */
    SoundHandle loopSound;          /* 0x20 */
    signed char saveSlot;           /* 0x24 */
    unsigned char paused;           /* 0x25 */
} DamLeakState;

typedef struct SavedLeak {
    float strength;                 /* 0x00 */
    float health;                   /* 0x04 */
    float size;                     /* 0x08 */
    Moby *moby;                     /* 0x0C */
} SavedLeak;

/* Number of save slots in use. */
typedef struct LeakCount {
    int value;                      /* 0x00 */
} LeakCount;

/* Total health of all leaks. */
typedef struct LeakTotal {
    float health;                   /* 0x00 */
} LeakTotal;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_UpVector;
extern int G_levelId;
extern SoundHandle G_invalidSoundHandle;
extern LeakCount D_L27_0020B920;
extern LeakTotal D_L27_0020B924;
extern unsigned char D_L27_0020B928;
extern SavedLeak D_L27_00342408[6];
extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);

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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->handle = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Enters a moby in the world grid with its own collision attributes. */
static __inline__ void RegisterMoby(WorldGridIntersectResult *link, const Moby *moby)
{
    InitLink(link, moby);
    AddLink(link, GetCollisionAttributes(moby));
}

static __inline__ void SetVector(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Moves a point along a direction. */
static __inline__ void Advance(VEC4 *out, const VEC3 *dir, float distance)
{
    out->x += dir->x * distance;
    out->y += dir->y * distance;
    out->z += dir->z * distance;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes a matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->row[0], up, &m->row[2]);
    m->row[0].w = 0.0f;
    Normalize(&m->row[0]);
    Cross(&m->row[1], (const VEC3 *)&m->row[2], &m->row[0]);
    m->row[1].w = 0.0f;
}

int DamLeak_Init__FP4Moby(Moby *self)
{
    DamLeakParams *params = self->params;
    DamLeakState *state = self->state;
    unsigned int i;

    if (params->target != 0 && params->unk_08 != 0) {
        RegisterMoby(&state->link, self);
        {
            VEC3 dir;
            CollSurfaceInfo info;
            float distance;

            Negate(&dir, &self->matrix.row[2]);
            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                    &distance, &info, (const VEC3 *)&self->matrix.row[3], &dir, 100.0f, 0x229, 0x200, 0, 0)) {
                Advance(&self->matrix.row[3], &dir, distance);
                SetVector(&self->matrix.row[2], info.normal.x, info.normal.y, info.normal.z);
                Advance(&self->matrix.row[3], (const VEC3 *)&self->matrix.row[2], -1.0f);
                BuildBasis(&self->matrix, &G_UpVector);
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }

    state->strength = 1.0f;
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xDF5F3EBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    state->size = 0.0f;
    state->plugger = 0;
    state->plugClaim = 0;
    state->paused = 0;
    state->sound = G_invalidSoundHandle;
    state->loopSound = G_invalidSoundHandle;
    self->timer = 5.0f;
    state->saveSlot = -1;
    for (i = 0; i < 6; i++) {
        const SavedLeak *saved = &D_L27_00342408[i];

        if (saved->moby == self) {
            state->saveSlot = i;
            state->strength = saved->strength;
            state->health = saved->health;
            state->size = saved->size;
            break;
        }
    }
    if (state->saveSlot < 0) {
        SavedLeak *saved;

        state->saveSlot = D_L27_0020B920.value;
        D_L27_0020B920.value++;
        saved = &D_L27_00342408[state->saveSlot];
        saved->strength = state->strength;
        saved->health = state->health;
        saved->size = state->size;
        saved->moby = self;
    }
    D_L27_0020B924.health += state->health
        + state->strength * ENEMYSTATS_GetHealth__FUiUib(0x40CECE24, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    D_L27_0020B928 = 0;
    return 1;
}

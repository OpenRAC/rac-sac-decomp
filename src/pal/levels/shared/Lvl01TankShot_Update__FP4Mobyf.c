/* Lvl01TankShot_Update__FP4Mobyf -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the tank shot along its arc and makes it explode when it hits the world or
 * its time is over; until then draws the reticle on the target and the glow.
 * The collision filter is set through a null pointer when the owner's type lacks the
 * flag 0x4000, as in the original.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct Reticle {
    char pad_00[0x48];
} Reticle;

typedef struct TankShotState {
    struct Moby *source;    /* 0x00 */
    char pad_04[0x4];
    VEC3 velocity;          /* 0x08 */
    VEC3 target;            /* 0x14 */
    VEC3 floorNormal;       /* 0x20 */
    float time;             /* 0x2C */
    Reticle reticle;        /* 0x30 */
} TankShotState;

typedef struct FilterMethod {
    short thisOffset;                 /* 0x00 */
    short index;
    int (*call)(void *self, int keep, int add); /* 0x04 */
} FilterMethod;

typedef struct EnemyContentVtbl {
    char pad_00[0x10];
    FilterMethod setCollisionFilter;  /* 0x10 */
} EnemyContentVtbl;

typedef struct EnemyContent {
    float health;                     /* 0x00 */
    const EnemyContentVtbl *vtbl;     /* 0x04 */
} EnemyContent;

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;               /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                   /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                         /* 0x30 */
    float unk_3C;
    MobyType *type;                   /* 0x40 */
    char pad_44[0x14];
    void *state;                      /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;               /* 0x64 */
    char pad_68[0x8];
    float timer;                      /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    float normal[4];                  /* 0x00 */
    Moby *moby;                       /* 0x10 */
    int type;                         /* 0x14 */
} __attribute__((aligned(16))) CollSurfaceInfo;

struct DRAW_RenderContext;

extern const float g_reticle_defaultNormalOffset;
extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int color);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *context, void *arg), void *arg, unsigned int priority);
extern void Lvl01TankShot_DrawGlow__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *object);
extern void Lvl01TankShot_Explode__FP4Moby(Moby *self);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = origin + dir * distance */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *origin, const VEC3 *dir, float distance)
{
    out->x = origin->x + dir->x * distance;
    out->y = origin->y + dir->y * distance;
    out->z = origin->z + dir->z * distance;
}

/* Normalizes a vector and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

static __inline__ void SetCollisionFilter(EnemyContent *content, int keep, int add)
{
    const FilterMethod *method = &content->vtbl->setCollisionFilter;

    method->call((char *)content + method->thisOffset, keep, add);
}

void Lvl01TankShot_Update__FP4Mobyf(Moby *self, float dt)
{
    TankShotState *state = self->state;
    Moby *owner = state->source;
    EnemyContent *content;
    VEC3 oldPos;
    VEC3 direction;
    CollSurfaceInfo info;
    float distance;
    float length;
    unsigned int color;

    if (owner != 0 && (owner->flags & 6)) {
        state->source = 0;
        owner = 0;
    }
    Copy(&oldPos, &self->pos);
    Add(&self->pos, &state->velocity);
    state->velocity.y -= 2.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
    self->timer += 1.0f;
    if (self->timer >= state->time) {
        Lvl01TankShot_Explode__FP4Moby(self);
        return;
    }
    Subtract(&direction, &self->pos, &oldPos);
    length = Normalize(&direction);
    content = 0;
    if (owner != 0) {
        if (owner->type->info->flags & 0x4000) {
            content = owner->state;
        }
        SetCollisionFilter(content, -1, 8);
    }
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &oldPos, &direction, length, 0x28, 0, 0, 0)) {
        PointAlong(&self->pos, &oldPos, &direction, distance);
        Lvl01TankShot_Explode__FP4Moby(self);
        return;
    }
    if (owner != 0) {
        SetCollisionFilter(content, ~8, 0);
    }
    color = COLOR_Lerp__FUiUif(0x7700FFFF, 0x770000FF, self->timer / state->time);
    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &state->target, &state->floorNormal, g_reticle_defaultNormalOffset, color);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(Lvl01TankShot_DrawGlow__FPC18DRAW_RenderContextPv, self, 0);
}

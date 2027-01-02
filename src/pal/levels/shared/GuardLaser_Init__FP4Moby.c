/* GuardLaser_Init__FP4Moby -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a guard laser: its fade speed, start phase and direction, and the
 * surface the beam hits below it, where the scorch mark is prepared.
 *
 * Each result of the direction comparison is reduced to a byte and the last one is
 * tested again before it is stored; the retail code does the same.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    float pad_0C;
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct TriggerLink { void *trigger; } TriggerLink;

typedef struct GuardLaserParams {
    int unk_00;
    float fadeTime;             /* 0x04 */
    struct Moby *turrets[2];    /* 0x08 */
    TriggerLink trigger;        /* 0x10 */
    float phase;                /* 0x14 */
    float unk_18;               /* 0x18 */
    float unk_1C;               /* 0x1C */
    struct Moby *partner;       /* 0x20 */
    unsigned char fadeIn;       /* 0x24 */
} GuardLaserParams;

typedef struct SecurityLaserBeam { char pad_00[0x114]; } SecurityLaserBeam;

typedef struct GuardLaserState {
    float fadeSpeed;            /* 0x000 */
    SecurityLaserBeam beam;     /* 0x004 */
    VEC3 left;                  /* 0x118 */
    VEC3 up;                    /* 0x124 */
    unsigned char pointsDown;   /* 0x130 */
    float hitHeight;            /* 0x134 */
    int sound;                  /* 0x138 */
    int unk_13C;
    float hitDistance;          /* 0x140 */
    unsigned char unk_144;      /* 0x144 */
    VEC3 hitNormal;             /* 0x148 */
} GuardLaserState;

typedef struct Moby {
    VEC3 left;                  /* 0x00 */
    float pad_0C[5];
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    GuardLaserParams *params;   /* 0x54 */
    GuardLaserState *state;     /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
    unsigned char drawDistance; /* 0x76 */
} Moby;

typedef struct SoundHandle { int id; } SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern const VEC3 G_DownVector;
extern const VEC3 G_UpVector;
extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *origin, float length, int flags, int arg5);
extern void SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(SecurityLaserBeam *beam);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) return lo;
    if (*hi < *v) return hi;
    return v;
}

typedef struct Bool { unsigned char value; } Bool;

static __inline__ int IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 1e-5f;
}

static __inline__ Bool IsSameVector(const VEC3 *a, const VEC3 *b)
{
    Bool same;

    same.value = (unsigned char)IsNear(a->x, b->x) && (unsigned char)IsNear(a->y, b->y) && (unsigned char)IsNear(a->z, b->z);
    return same;
}

int GuardLaser_Init__FP4Moby(Moby *self)
{
    GuardLaserParams *params = self->params;
    GuardLaserState *state = self->state;
    CollSurfaceInfo info;
    float distance;
    float phase;

    state->fadeSpeed = (1.0f / 25.0f) / params->fadeTime;
    CopyVector(&state->left, &self->left);
    CopyVector(&state->up, &self->forward);
    state->sound = G_invalidSoundHandle.id;
    {
        float lo = 0.0f, hi = 1.0f;

        phase = *ClampRef(&params->phase, &lo, &hi);
    }
    params->phase = phase;
    if (params->fadeIn) {
        self->timer = phase;
        self->phase = 0;
    } else {
        self->phase = 1;
        self->timer = 1.0f - phase;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)) {
        self->drawDistance = 50;
    }
    self->drawFlags = 0xFFFE;
    state->pointsDown = IsSameVector(&self->forward, &G_DownVector).value;
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &self->pos, 15.0f, 0x228, 0)) {
        state->hitHeight = self->pos.y - distance;
        state->hitDistance = distance;
        CopyVector(&state->hitNormal, &info.normal);
    } else {
        state->hitHeight = 0.0f;
        CopyVector(&state->hitNormal, &G_UpVector);
    }
    state->unk_144 = 1;
    if (params->unk_18 < params->unk_1C) {
        params->unk_18 = 1.0f;
        params->unk_1C = 0.0f;
    }
    SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(&state->beam);
    return 1;
}

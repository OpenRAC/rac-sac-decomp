/* GuardLaser_Update__FP4Mobyf -- 1844 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sweeps a guard laser from side to side along the ground, raises the alarm
 * when the beam touches Clank, and waits for the linked turrets once it is off.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    float pad_0C;
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

struct Trigger;
struct MobyCollPrim;
struct MATRIX4;
struct DRAW_RenderContext;

typedef struct GuardLaserParams {
    float width;                /* 0x00 */
    float fadeTime;             /* 0x04 */
    struct Moby *turrets[2];    /* 0x08 */
    const struct Trigger *trigger;  /* 0x10 */
    float phase;                /* 0x14 */
    float maxPhase;             /* 0x18 */
    float minPhase;             /* 0x1C */
} GuardLaserParams;

typedef struct SecurityLaserBeam {
    char pad_00[0xC0];
    VEC3 start;                 /* 0xC0 */
    VEC3 end;                   /* 0xCC */
    char pad_D8[0x3C];
} SecurityLaserBeam;

typedef struct GuardLaserState {
    float fadeSpeed;            /* 0x000 */
    SecurityLaserBeam beam;     /* 0x004 */
    VEC3 left;                  /* 0x118 */
    VEC3 up;                    /* 0x124 */
    unsigned char pointsDown;   /* 0x130 */
    float hitHeight;            /* 0x134 */
    unsigned int sound;         /* 0x138 */
    int unk_13C;
    float hitDistance;          /* 0x140 */
    unsigned char needsStart;   /* 0x144 */
    VEC3 hitNormal;             /* 0x148 */
} GuardLaserState;

typedef struct MobyCollision {
    unsigned char numPrims;     /* 0x00 */
    char pad_01[3];
    const struct MobyCollPrim *prims;   /* 0x04 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollision *collision;   /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC3 left;                  /* 0x00 */
    float pad_0C;
    VEC3 up;                    /* 0x10 */
    float pad_1C;
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
    float pad_3C;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    GuardLaserParams *params;   /* 0x54 */
    GuardLaserState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct GuardLaserConfig {
    char beam[0x28];            /* 0x00 */
    char dust[0x24];            /* 0x28 */
    char burst[4];              /* 0x4C */
} GuardLaserConfig;

extern PLAYER *g_pActivePlayer;
extern const GuardLaserConfig D_L04_002CD080;

extern float sqrtf(float x);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(
    SecurityLaserBeam *beam, const void *dust, const void *config, const void *burst);
extern void SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(SecurityLaserBeam *beam, const VEC3 *normal);
extern void GuardLaser_RenderCallback__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*draw)(const struct DRAW_RenderContext *, void *), void *arg, unsigned int order);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *origin, const VEC3 *dir, float length, const struct MobyCollPrim *prims, int count, const struct MATRIX4 *matrix);
extern void GuardLaser_Alert__FP4Moby(Moby *self);
extern void GuardLaser_TurnOff__FP4Moby(Moby *self);
extern int SentryTurret02_IsActive__FP4Moby(Moby *turret);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int loop, float f2, float f3, float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Normalizes a vector and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(len2);
    inv = 1.0f / length;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return length;
}

static __inline__ void StartBeam(SecurityLaserBeam *beam, const GuardLaserConfig *config)
{
    SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(
        beam, config->dust, config->beam, config->burst);
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void GuardLaser_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    GuardLaserParams *params = self->params;
    GuardLaserState *state = self->state;
    unsigned int i;

    if (params->trigger != 0 && !GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
        return;
    }
    if (self->mode == 0 || self->mode == 2) {
        VEC3 pos;

        if (self->phase == 0) {
            self->timer += state->fadeSpeed;
            if (self->timer >= params->maxPhase) {
                self->timer = params->maxPhase;
                self->phase = 1;
            }
        }
        if (self->phase == 1) {
            self->timer -= state->fadeSpeed;
            if (self->timer <= params->minPhase) {
                self->timer = params->minPhase;
                self->phase = 0;
            }
        }
        AddScaled(&pos, &self->pos, &state->left, self->timer * params->width - params->width * 0.5f);
        if (!state->pointsDown) {
            CollSurfaceInfo info;
            float distance;

            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &pos, &state->up,
                                                                                   15.0f, 0x228, 0, 0, 0)) {
                state->hitDistance = distance;
                AddScaled(&pos, &pos, &state->up, distance);
                CopyVector(&state->beam.end, &pos);
                CopyVector(&state->hitNormal, &info.normal);
            } else {
                VEC3 delta;
                float t;

                AddScaled(&pos, &pos, &state->up, state->hitDistance);
                Subtract(&delta, &pos, &self->pos);
                t = (state->hitHeight - self->pos.y) / delta.y;
                AddScaled(&pos, &self->pos, &delta, t);
            }
        } else {
            pos.y = state->hitHeight;
        }
        {
            VEC3 dir;

            Subtract(&dir, &pos, &self->pos);
            Normalize(&dir);
            CopyVector(&self->forward, &dir);
            Cross(&self->left, &self->up, &self->forward);
        }
        if (self->mode == 0) {
            VEC3 normal;

            CopyVector(&state->beam.end, &pos);
            if (state->needsStart) {
                CopyVector(&state->beam.start, &self->pos);
                StartBeam(&state->beam, &D_L04_002CD080);
                state->needsStart = 0;
            }
            DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(GuardLaser_RenderCallback__FPC18DRAW_RenderContextPv, state, 0);
            Negate(&normal, &self->up);
            SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(&state->beam, &normal);
            if (FlatDistanceSquared(GAMETARGET_GetTargetPos__Fv(), &self->pos) <= 64.0f) {
                const Moby *moby = g_pActivePlayer->moby;
                const MobyCollision *collision;
                VEC3 dir;
                float length;

                Subtract(&dir, &state->beam.end, &state->beam.start);
                length = Normalize(&dir);
                collision = moby->type->forms[moby->form].collision;
                if ((unsigned char)MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(
                        &state->beam.start, &dir, length, collision->prims, collision->numPrims,
                        (const struct MATRIX4 *)moby)) {
                    GuardLaser_Alert__FP4Moby(self);
                    return;
                }
            }
            for (i = 0; i < 2; i++) {
                if (params->turrets[i] != 0 && SentryTurret02_IsActive__FP4Moby(params->turrets[i])) {
                    GuardLaser_TurnOff__FP4Moby(self);
                    break;
                }
            }
            if (!SOUND_IsHandleValid__FUi(state->sound)) {
                state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x89EC6BAB, 0xD2263EF5, &self->pos,
                                                                             1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            } else {
                SOUND_SetPosition__FUiPC4VEC3(state->sound, &self->pos);
            }
        }
    } else {
        int finished = 1;

        for (i = 0; i < 2; i++) {
            if (params->turrets[i] != 0 && !(params->turrets[i]->flags & 1)) {
                params->turrets[i] = 0;
            }
            if (params->turrets[i] != 0) {
                finished = 0;
                if (SentryTurret02_IsActive__FP4Moby(params->turrets[i])) {
                    return;
                }
            }
        }
        if (finished) {
            self->flags |= 0x10;
        } else {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 3.0f) {
                self->timer = 0.0f;
                self->mode = 0;
            }
        }
    }
}

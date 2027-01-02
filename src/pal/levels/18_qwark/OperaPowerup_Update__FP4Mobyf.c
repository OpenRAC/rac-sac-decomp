/* OperaPowerup_Update__FP4Mobyf -- 1648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the energy powerup of the laser verse: it grows, waits for the player
 * while it bobs and turns, then jumps to the player, shrinks and disappears.
 * It is destroyed at once in any other verse. The hold phase lasts zero
 * seconds, so its time test is true at the first step, and the height curve of
 * the jump adds a constant term of zero. At the end the turned axes are stored
 * at full size first and then overwritten with their scaled values.
 */

#define STEP (1.0f / 25.0f)
#define LASER_VERSE 2

enum { MODE_GROW, MODE_WAIT, MODE_TAKEN };
enum { PHASE_JUMP, PHASE_HOLD, PHASE_SHRINK };

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct FLARE_Cluster {
    char pad_00[0x30];
} FLARE_Cluster;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
} FLARE_ClusterConfig;

typedef struct FlareConfig {
    char pad_00[8];
    FLARE_ClusterConfig cluster;    /* 0x08 */
} FlareConfig;

typedef struct PowerupState {
    FLARE_Cluster flares;           /* 0x00 */
    VEC2 bob;                       /* 0x30 */
    VEC2 turn;                      /* 0x38 */
    float scale;                    /* 0x40 */
    VEC2 start;                     /* 0x44 */
} PowerupState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    PowerupState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern FlareConfig g_AttentionGetter_flareConfig;
extern float D_L18_0021445C;
extern float D_L18_00214460;
extern float D_L18_00214464;
extern float D_L18_00214468;

extern float sqrtf(float x);
extern int OperaController_GetCurrentVerse__Fv(void);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int count);
extern void OperaPowerup_DrawCB__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*draw)(const DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void OperaLaserQwark_AddEnergy__Ff(float amount);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(Moby *moby, float scale)
{
    Scale(&moby->right, scale);
    Scale(&moby->up, scale);
    Scale(&moby->forward, scale);
}

static __inline__ float DistanceXZSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float Cubic(float t, float a, float b, float c, float d)
{
    float t2 = t * t;

    return t2 * a * t + t2 * b + t * c + d;
}

static __inline__ void SetScale(Moby *self, PowerupState *state, float scale)
{
    ScaleAxes(self, scale / state->scale);
    state->scale = scale;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* Smooth step between two values. */
static __inline__ float Ease(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    {
        float t2 = t * t;

        return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
    }
}

static __inline__ void EaseXZ(VEC3 *out, const VEC2 *from, const VEC3 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->z = Ease(&from->y, &to->z, t);
}

static __inline__ void UpdateFlares(FLARE_Cluster *cluster, const FlareConfig *config)
{
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(cluster, &config->cluster, 2);
}

static __inline__ void SetXZ(VEC4 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static __inline__ void ScaleXZ(VEC4 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void FollowTarget(Moby *self)
{
    const VEC3 *target = GAMETARGET_GetTargetPos__Fv();

    self->pos.x = target->x;
    self->pos.z = target->z;
}

void OperaPowerup_Update__FP4Mobyf(Moby *self, float dt)
{
    PowerupState *state = self->state;
    int bobbing;

    if (OperaController_GetCurrentVerse__Fv() != LASER_VERSE) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    bobbing = 1;
    if (self->mode == MODE_GROW) {
        self->timer += STEP;
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        ScaleAxes(self, self->timer / state->scale);
        state->scale = self->timer;
        if (self->timer >= 1.0f) {
            self->mode = MODE_WAIT;
            self->timer = 0.0f;
        }
    } else if (self->mode == MODE_WAIT) {
        const VEC3 *pos = &self->pos;

        UpdateFlares(&state->flares, &g_AttentionGetter_flareConfig);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(OperaPowerup_DrawCB__FPC18DRAW_RenderContextPv, self, 0);
        if (DistanceXZSq(GAMETARGET_GetTargetPos__Fv(), pos) <= 16.0f) {
            OperaLaserQwark_AddEnergy__Ff(1.0f);
            state->start.x = pos->x;
            state->start.y = pos->z;
            self->mode = MODE_TAKEN;
            self->phase = PHASE_JUMP;
            self->timer = 0.0f;
        }
    } else if (self->mode == MODE_TAKEN) {
        bobbing = 0;
        if (self->phase == PHASE_JUMP) {
            self->timer += STEP;
            if (self->timer >= 1.0f) {
                self->phase = PHASE_HOLD;
                self->timer = 0.0f;
                return;
            }
            self->pos.y = Cubic(self->timer, 7.0f, -22.0f, 18.0f, 0.0f);
            EaseXZ(&self->pos, &state->start, GAMETARGET_GetTargetPos__Fv(), self->timer);
            SetScale(self, state, Lerp(1.0f, 0.5f, self->timer));
        } else if (self->phase == PHASE_HOLD) {
            FollowTarget(self);
            self->timer += STEP;
            if (self->timer >= 0.0f) {
                self->timer = 0.0f;
                self->phase = PHASE_SHRINK;
                return;
            }
        } else {
            FollowTarget(self);
            self->timer += 2.0f * STEP;
            if (self->timer >= 1.0f) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            SetScale(self, state, Lerp(0.5f, 0.01f, self->timer));
        }
    }
    if (bobbing) {
        float distance;
        float height;
        float c = D_L18_00214460;
        float s = D_L18_0021445C;
        float x = state->bob.x * c - state->bob.y * s;
        float y = state->bob.y * c + state->bob.x * s;

        state->bob.x = x;
        state->bob.y = y;
        distance = sqrtf(DistanceXZSq(GAMETARGET_GetTargetPos__Fv(), &self->pos));
        if (distance > 40.0f)
            distance = 40.0f;
        height = distance * 0.5f * 0.025f * 5.0f;
        self->pos.y = height + x * height;
    }
    {
        float c = D_L18_00214468;
        float s = D_L18_00214464;
        float x = state->turn.x * c - state->turn.y * s;
        float y = state->turn.y * c + state->turn.x * s;

        state->turn.x = x;
        state->turn.y = y;
        SetXZ(&self->forward, x, y);
        ScaleXZ(&self->forward, state->scale);
        SetXZ(&self->right, y, -x);
        ScaleXZ(&self->right, state->scale);
    }
}

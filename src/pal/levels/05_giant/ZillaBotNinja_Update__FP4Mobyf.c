/* ZillaBotNinja_Update__FP4Mobyf -- 2348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame state machine of a ninja in the giant robot fight: waits for the
 * tutorial, grows, chases and attacks the player, flies as a projectile and
 * shrinks away when all ninjas are dismissed.
 *
 * The retail code itself computes the raised center of a launched ninja without reading
 * it, and stores a zero scale that is overwritten before it is read.
 */

typedef unsigned int u32;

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
    VEC4 left;                      /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float targetAngle;              /* 0x0C */
    char pad_10[0x24];
} Navigate;

typedef struct Launch {
    char pad_00[0x1C];
} Launch;

typedef struct NinjaState {
    char pad_00[0x20];
    Navigate navigate;              /* 0x20 */
    Launch launch;                  /* 0x54 */
    float scale;                    /* 0x70 */
    float startScale;               /* 0x74 */
    unsigned char controllerIndex;  /* 0x78 */
    unsigned char hitPlayer;        /* 0x79 */
    unsigned char cameraHint;       /* 0x7A */
} NinjaState;

/* One enemy known to the controller. */
typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct ControllerState {
    EnemySlot slots[1];             /* 0x00, one per enemy */
} ControllerState;

struct NavigateParams;
struct SpringParams;

extern unsigned char D_L05_00203878;
extern Moby *D_L05_0020386C;
extern const char D_L05_00237C18[];
extern const struct NavigateParams D_L05_00239228;
extern const struct SpringParams D_L05_00239234;
extern PLAYER *g_pActivePlayer;

extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, u32 slot);
extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, u32 slot);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, u32 slot);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int GU_CameraHint__FPC4VEC3PifP6PLAYER(const VEC4 *pos, int *arg, float f, PLAYER *player);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, u32 flags, const struct SpringParams *params);
extern int GU_DamageTarget__FPC7MATRIX4Uifff(const MATRIX4 *matrix, u32 flags, float range, float height, float cosAngle);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, u32 flags, float yClamp);
extern int Launch_Update__FP6LaunchP7MATRIX4f(Launch *launch, MATRIX4 *matrix, float f);
extern void ZillaBotNinja_SetScale__FP4Mobyf(Moby *self, float scale);
extern int ZillaBotNinja_DamageBuildings__FP4Mobyfb(Moby *self, float radius, int explode);
extern void ZillaBotNinja_Attack__FP4Moby(Moby *self);
extern void ZillaBotNinja_Explode__FP4Moby(Moby *self);
extern void ZillabotNinja_Moved__FP4Moby(Moby *self);

#define FRAME_TIME  (1.0f / 25.0f)
#define FULL_SCALE  8.0f

enum {
    NINJA_GROW,
    NINJA_WAIT,
    NINJA_CHASE,
    NINJA_ATTACK,
    NINJA_THROWN,
    NINJA_STUNNED,
    NINJA_LAUNCHED,
    NINJA_SHRINK
};

static __inline__ void Vec3Copy(VEC3 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled(VEC4 *dst, const VEC4 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ float DistSqXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char IsTimerDone(const float *timer)
{
    unsigned char done = NearlyEqual(*timer, 1.0f);

    if (done)
        return 1;
    return 0;
}

static __inline__ float SmoothStep(float t)
{
    float t2 = t * t;

    return t2 * -2.0f * t + t2 * 3.0f;
}

static __inline__ float GrowScaleAt(float from, float t)
{
    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return FULL_SCALE;
    return (FULL_SCALE - from) * SmoothStep(t) + from;
}

static __inline__ float ShrinkScaleAt(float t)
{
    if (t <= 0.0001f)
        return FULL_SCALE;
    if (t >= 0.999f)
        return 0.1f;
    return (0.1f - FULL_SCALE) * SmoothStep(t) + FULL_SCALE;
}

static __inline__ EnemySlot *GetSlot(const Moby *controller, u32 index)
{
    ControllerState *state = controller->state;

    return &state->slots[index];
}

/* Advances the timer and eases the scale; true once the timer has run out. */
static __inline__ unsigned char GrowScale(float *scale, float *timer, float from)
{
    *timer += FRAME_TIME;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *scale = GrowScaleAt(from, *timer);
    return IsTimerDone(timer);
}

static __inline__ unsigned char ShrinkScale(float *scale, float *timer)
{
    *timer += FRAME_TIME;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *scale = ShrinkScaleAt(*timer);
    return IsTimerDone(timer);
}

void ZillaBotNinja_Update__FP4Mobyf(Moby *self, float dt)
{
    NinjaState *state = self->state;
    unsigned char mode;

    if (D_L05_00203878 && self->mode != NINJA_SHRINK) {
        if (GetSlot(D_L05_0020386C, state->controllerIndex)->flags & 1)
            EnemyController_StopChase__FP4MobyUi(D_L05_0020386C, state->controllerIndex);
        self->timer = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 6, 0.125f, 0, 1, self->timer);
        self->mode = NINJA_SHRINK;
    }

    mode = self->mode;
    if (mode == NINJA_WAIT) {
        if (state->cameraHint)
            GU_CameraHint__FPC4VEC3PifP6PLAYER(&self->matrix.pos, 0, 30.0f, 0);
        self->timer += FRAME_TIME;
        if (self->timer >= 2.0f && !HUDHELP_IsHelpShowingWith__Fi(-0x1B9)
            && HUDHELP_WasShown__Fi(-0x1B9) && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x11, 0.125f, 0, 1, 0.0f);
            HUDHELP_showHelp__FPCciUibT3(D_L05_00237C18, -0x1BA, 0xFFFFFFFF, 0, 0);
            self->timer = 0.0f;
            self->mode = NINJA_GROW;
            state->startScale = state->scale;
        }
    } else if (mode == NINJA_GROW) {
        float scale;

        if (state->cameraHint)
            GU_CameraHint__FPC4VEC3PifP6PLAYER(&self->matrix.pos, 0, 30.0f, 0);
        if (GrowScale(&scale, &self->timer, state->startScale)) {
            EnemyController_StartChase__FP4MobyUi(D_L05_0020386C, state->controllerIndex);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xB, 0.125f, 0, 1, 0.0f);
            self->phase = 0;
            self->mode = NINJA_CHASE;
        }
        ZillaBotNinja_SetScale__FP4Mobyf(self, scale);
    } else if (mode == NINJA_CHASE) {
        int chase;

        ZillaBotNinja_SetScale__FP4Mobyf(self, 1.0f);
        chase = EnemyController_UpdateChase__FP4MobyUi(D_L05_0020386C, state->controllerIndex);
        if (self->phase == 0) {
            Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&state->navigate, self, &D_L05_00239228, 0, 1.0f);
            ZillaBotNinja_DamageBuildings__FP4Mobyfb(self, 2.0f, 0);
            if (chase == 2) {
                ZillaBotNinja_Attack__FP4Moby(self);
            } else if (chase == 3) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.333f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            ZillaBotNinja_SetScale__FP4Mobyf(self, 1.0f);
            GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&self->matrix, &state->navigate.turnSpeed, &state->navigate.targetAngle, 0, &D_L05_00239234);
            ZillaBotNinja_SetScale__FP4Mobyf(self, FULL_SCALE);
            if (chase == 2) {
                ZillaBotNinja_Attack__FP4Moby(self);
            } else if (chase == 1) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xB, 0.125f, 0, 1, 0.0f);
                self->phase = 0;
            }
        }
        ZillaBotNinja_SetScale__FP4Mobyf(self, FULL_SCALE);
    } else if (mode == NINJA_ATTACK) {
        ZillaBotNinja_SetScale__FP4Mobyf(self, 1.0f);
        if (self->phase == 0) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(self);

            if (time >= 14.0f / 30.0f && time <= 20.0f / 30.0f) {
                if (GU_DamageTarget__FPC7MATRIX4Uifff(&self->matrix, 0, 6.0f, 256.0f, 0.99f)
                    && PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(6.0f, 2, 2, &self->matrix.pos, &self->matrix.up, self, 0) == 2)
                    state->hitPlayer = 1;
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                if (DistSqXZ(&g_pActivePlayer->matrix.pos, &self->matrix.pos) > 256.0f) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xB, 0.125f, 0, 1, 0.0f);
                    self->phase = 0;
                    self->mode = NINJA_CHASE;
                } else {
                    ZillaBotNinja_Attack__FP4Moby(self);
                }
            }
        } else if (self->phase == 1) {
            ZillaBotNinja_SetScale__FP4Mobyf(self, 1.0f);
            GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&self->matrix, &state->navigate.turnSpeed, &state->navigate.targetAngle, 0, &D_L05_00239234);
            ZillaBotNinja_SetScale__FP4Mobyf(self, FULL_SCALE);
            self->timer -= FRAME_TIME;
            if (self->timer <= 0.0f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
                self->anim->speed = 0.6f;
                self->phase = 0;
            }
        }
        ZillaBotNinja_SetScale__FP4Mobyf(self, FULL_SCALE);
    } else if (mode == NINJA_THROWN) {
        if (ZillaBotNinja_DamageBuildings__FP4Mobyfb(self, 5.0f, 1))
            return;
        AddScaled(&self->matrix.pos, &g_pActivePlayer->matrix.up, 12.0f * FRAME_TIME);
        self->timer += FRAME_TIME;
        if (self->timer >= 0.25f)
            ZillaBotNinja_Attack__FP4Moby(self);
    } else if (mode == NINJA_STUNNED) {
        self->timer += FRAME_TIME;
        if (self->timer >= 2.0f)
            ZillaBotNinja_Attack__FP4Moby(self);
    } else if (mode == NINJA_LAUNCHED) {
        VEC3 center;

        ZillaBotNinja_SetScale__FP4Mobyf(self, 1.0f);
        Vec3Copy(&center, &self->matrix.pos);
        center.y += 2.0f;
        if (ZillaBotNinja_DamageBuildings__FP4Mobyfb(self, 5.0f, 1))
            return;
        if (Launch_Update__FP6LaunchP7MATRIX4f(&state->launch, &self->matrix, 2.0f) || self->matrix.pos.y <= -2.0f) {
            ZillaBotNinja_Explode__FP4Moby(self);
            return;
        }
        ZillaBotNinja_SetScale__FP4Mobyf(self, FULL_SCALE);
    } else if (mode == NINJA_SHRINK) {
        float scale = 0.0f;

        if (ShrinkScale(&scale, &self->timer)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        ZillaBotNinja_SetScale__FP4Mobyf(self, scale);
    }
    ZillabotNinja_Moved__FP4Moby(self);
}

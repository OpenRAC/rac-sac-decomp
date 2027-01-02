/* Update__17StaticMidge_Stompf -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chases the player to stomp on him: fixes the target a little behind him once he is
 * near, waits out a stomp with a spray of sparks, and damages whatever is in reach.
 * The results of the alert update and of setting the target position are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AlertStateData {
    struct Alert_Data *data;        /* 0x00 */
    const struct Alert_Config *config; /* 0x04 */
    struct Moby *moby;              /* 0x08 */
} AlertStateData;

typedef struct MidgeParams {
    char pad_00[0x43];
    unsigned char alwaysAlert;      /* 0x43 */
} MidgeParams;

typedef struct MidgeVars {
    char pad_00[0x54];
    unsigned char noAlert;          /* 0x54 */
} MidgeVars;

typedef struct Sub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} Sub;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    MidgeParams *params;            /* 0x54 */
    MidgeVars *state;               /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
} STREAK_SphereEmitter;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BasicChaseConfig {
    char pad_00[0x10];
    const NavigateParams *navigate; /* 0x10 */
} BasicChaseConfig;

typedef struct StaticMidge_Stomp {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    Navigate *navigate;             /* 0x0C */
    const BasicChaseConfig *config; /* 0x10 */
    char pad_14[0x10];
    AlertStateData *alert;          /* 0x24 */
    char pad_28[8];
    float stompTime;                /* 0x30 */
    const float *speed;             /* 0x34 */
    unsigned char targetSet;        /* 0x38 */
    char pad_39[3];
    int moveResult;                 /* 0x3C */
} StaticMidge_Stomp;

extern PLAYER *g_pActivePlayer;
extern STREAK_SphereEmitter D_L19_00278CD0;
extern int D_L19_00278C9C;
extern float G_yClampDist;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, struct Alert_Data *data, const Moby *matrix, unsigned int level);
extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int target, const VEC3 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int wanted, float age, float step);
extern void StaticMidge_Moved__FP4Moby(Moby *moby);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern float FIRSTPERSON_GetPlayerCollisionAdd__FP6PLAYER(PLAYER *player);
extern void Damage__17StaticMidge_StompPC4VEC3fP4Moby(StaticMidge_Stomp *self, const VEC3 *pos, float radius, Moby *attacker);
extern float sqrtf(float x);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367432e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

void Update__17StaticMidge_Stompf(StaticMidge_Stomp *self, float dt)
{
    Moby *moby = self->context->moby;
    MidgeParams *params;
    VEC3 target;
    float radius;

    params = moby->params;
    if (!moby->state->noAlert) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(self->alert->moby, moby, self->alert->config, self->alert->data, moby, params->alwaysAlert ? 2 : 1);
    }
    CopyVec3(&target, &g_pActivePlayer->pos);
    if (!self->targetSet) {
        if (ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &moby->pos) < 4.0f) {
            VEC3 dir;

            self->targetSet = 1;
            Subtract(&dir, &target, &moby->pos);
            Normalize(&dir);
            AddScaled(&target, &target, &dir, 2.0f);
        }
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &target, 1);
    }
    GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 1.25f, 0);
    if (self->stompTime < 0.5f) {
        self->stompTime += 1.0f / 25.0f;
        if (self->stompTime < 0.375f) {
            CopyVec3(&D_L19_00278CD0.center, &moby->pos);
            EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L19_00278C9C, &D_L19_00278CD0, 1, 0.0f, 0.0f);
        }
    } else {
        moby->sub->speed = *self->speed;
        self->moveResult = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->config->navigate, 0, G_yClampDist);
    }
    StaticMidge_Moved__FP4Moby(moby);
    GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 1.25f, 0);
    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        radius = FIRSTPERSON_GetPlayerCollisionAdd__FP6PLAYER(g_pActivePlayer) + 0.5f;
    } else {
        radius = 0.5f;
    }
    Damage__17StaticMidge_StompPC4VEC3fP4Moby(self, &moby->pos, radius, moby);
}

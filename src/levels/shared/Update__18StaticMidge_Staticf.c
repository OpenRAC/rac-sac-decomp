/* Update__18StaticMidge_Staticf -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the electric attack: charges, shocks everything around the ball while the player
 * is near and in front, then ends. The target position fetched when the charge ends is
 * not used, nor are the results of the alert update and of creating the audio event.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct AudioEventConfig {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
} AudioEventConfig;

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

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    MidgeParams *params;            /* 0x54 */
    MidgeVars *state;               /* 0x58 */
    char pad_5C[0x14];
    float effectTime;               /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int target;            /* 0x2A4 */
} PLAYER;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_StaticConfig {
    int chargeAnim;                 /* 0x00 */
    int shockAnim;                  /* 0x04 */
    int endAnim;                    /* 0x08 */
} StaticMidge_StaticConfig;

typedef struct StaticMidge_Static {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const StaticMidge_StaticConfig *config; /* 0x0C */
    unsigned char done;             /* 0x10 */
    char pad_11[3];
    AlertStateData *alert;          /* 0x14 */
    char pad_18[4];
    VEC3 ballPos;                   /* 0x1C */
    unsigned int bolts[3];          /* 0x28 */
} StaticMidge_Static;

extern const VEC3 D_L19_002BC428;
extern const AudioEventConfig D_L19_002BC6B8;
extern PLAYER *g_pActivePlayer;

extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, struct Alert_Data *data, const Moby *matrix, unsigned int level);
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int type, int flag);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void UpdateBallEffects__18StaticMidge_Static(StaticMidge_Static *self);
extern void ShockInSphere__18StaticMidge_StaticPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrength(StaticMidge_Static *self, const VEC3 *pos, float radius, float damage, Moby *attacker, unsigned int formFlags, unsigned int typeFlags, unsigned int source, int type, int strength);
extern void ShockBoltData_Update__FUiP4VEC3(unsigned int handle, VEC3 *pos);
extern float sqrtf(float x);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->unk_00, config->unk_04, config->unk_08, config->unk_0C, pos, config->unk_10, config->unk_14);
}

static __inline__ void Subtract2D(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float Length2D(const VEC2 *v)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    return sqrtf(lengthSq);
}

static __inline__ void Scale2D(VEC2 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

void Update__18StaticMidge_Staticf(StaticMidge_Static *self, float dt)
{
    Moby *moby = self->context->moby;
    MidgeParams *params;
    VEC3 target;

    params = moby->params;
    if (!moby->state->noAlert) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(self->alert->moby, moby, self->alert->config, self->alert->data, moby, params->alwaysAlert ? 2 : 1);
    }
    moby->effectTime += dt;
    if (MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->chargeAnim) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 0, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->shockAnim, 0.125f, 0, 1, 0.0f);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&self->ballPos, moby, &D_L19_002BC428);
        }
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->shockAnim) {
        unsigned int i;

        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            VEC2 dir;
            float distance;
            int inFront;

            CreateAudioEvent(&D_L19_002BC6B8, &moby->pos);
            ENEMYTARGET_GetTargetPos__FUiP4VEC3(g_pActivePlayer->target, &target);
            Subtract2D(&dir, &target, &moby->pos);
            distance = Length2D(&dir);
            Scale2D(&dir, 1.0f / distance);
            inFront = dir.x * moby->forward.x + dir.z * moby->forward.z >= 0.9f;
            if (distance > 1.26f || !inFront) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->endAnim, 0.125f, 0, 1, 0.0f);
                return;
            }
        }
        UpdateBallEffects__18StaticMidge_Static(self);
        ShockInSphere__18StaticMidge_StaticPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrength(self, &self->ballPos, 0.55f, 1.0f, moby, 0x29, 1, 0xAE3E, 0, 0);
        for (i = 0; i < 3; i++) {
            ShockBoltData_Update__FUiP4VEC3(self->bolts[i], &self->ballPos);
        }
    } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->endAnim) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->done = 1;
        }
    }
}

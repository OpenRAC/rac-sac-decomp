/* Update__14WindFireAttackf -- 1068 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the kingpin to his starting place, then raises walls of wind and
 * goes through the cycle of aiming, firing and waiting for the next shot.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct FinalBossMovement {
    VEC2 direction;                         /* 0x00 */
} FinalBossMovement;

typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct KingpinState {
    char pad_00[0x58];
    int anim;                               /* 0x58 */
    FinalBossMovement movement;             /* 0x5C */
} KingpinState;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} MobyAnim;

typedef struct Moby {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;                         /* 0x48 */
    char pad_4C[0xC];
    KingpinState *state;                    /* 0x58 */
} Moby;

typedef struct FireWall {
    Moby *moby;                             /* 0x00 */
    int time;                               /* 0x04 */
} FireWall;

typedef struct VortexData {
    char pad_000[0x2F4];
} VortexData;

typedef struct WindFireData {
    int shotDelay;                          /* 0x000 */
    int timer;                              /* 0x004 */
    VEC3 *startPos;                         /* 0x008 */
    unsigned char active;                   /* 0x00C */
    FireWall walls[10];                     /* 0x010 */
    float emission;                         /* 0x060 */
    int wallCount;                          /* 0x064 */
    VEC2 prediction;                        /* 0x068 */
    VortexData vortex;                      /* 0x070 */
    int windTimer;                          /* 0x364 */
    int sound;                              /* 0x368 */
} WindFireData;

typedef struct KingpinContext {
    char pad_00[0xC];
    WindFireData *data;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} KingpinContext;

typedef struct WindFireAttack {
    int unk_00;                             /* 0x00 */
    KingpinContext *context;                /* 0x04 */
} WindFireAttack;

extern const SOUND_ASSET_HANDLE D_L30_0039DB48;
extern const FinalBossMovementConfig D_L30_0025D9C0;

extern float sqrtf(float x);
extern int LEVEL_GetDifficulty__Fv(void);
extern void WindWall_Spawn__FPC4VEC3(const VEC3 *pos);
extern void KlunkKingpin_CircleStrafe__FP4MobyP4VEC3(Moby *moby, VEC3 *target);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(FinalBossMovement *movement, Moby *moby, const FinalBossMovementConfig *config);
extern void Aim__14WindFireAttack(WindFireAttack *self);
extern void Fire__14WindFireAttack(WindFireAttack *self);
extern void SetupNewPrediction__14WindFireAttack(WindFireAttack *self);

static __inline__ void SetAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

static __inline__ float FlatDistance(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

static __inline__ float FlatDot(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

void Update__14WindFireAttackf(WindFireAttack *self, float dt)
{
    Moby *moby = self->context->moby;
    WindFireData *data = self->context->data;
    KingpinState *state = moby->state;

    if (data->active) {
        if (data->windTimer <= 0) {
            WindWall_Spawn__FPC4VEC3(&moby->pos);
            data->windTimer += 45;
        }
        data->windTimer--;
    } else {
        if (FlatDistance(data->startPos, &moby->pos) > 1.0f) {
            KlunkKingpin_CircleStrafe__FP4MobyP4VEC3(moby, data->startPos);
        } else {
            data->active = 1;
            SetAnim(moby, 0x12);
            data->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L30_0039DB48, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        return;
    }

    if (state->anim == 0x12) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            SetAnim(moby, 0x13);
        }
    } else if (state->anim == 0x13) {
        data->timer++;
        if (data->timer > 25) {
            data->timer = 0;
            SetAnim(moby, 0xD);
        }
    } else if (state->anim == 0xD) {
        float time;

        data->timer++;
        time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (time < 1.0f / 3.0f) {
            Aim__14WindFireAttack(self);
        } else if (time - moby->anim->speed * dt < 1.0f / 3.0f) {
            Fire__14WindFireAttack(self);
            SetupNewPrediction__14WindFireAttack(self);
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (FlatDot(&state->movement.direction, &moby->forward) < 0.707106769f) {
                SetAnim(moby, 0xB);
            } else {
                SetAnim(moby, 0xE);
            }
            data->shotDelay = LEVEL_GetDifficulty__Fv() * 2 + 4;
            data->emission = 0.0f;
        }
    } else {
        Aim__14WindFireAttack(self);
        data->shotDelay--;
        data->timer++;
        if (data->shotDelay <= 0) {
            SetAnim(moby, 0xD);
        } else if (state->anim == 0xB) {
            FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(&state->movement, moby, &D_L30_0025D9C0);
        } else if (FlatDot(&state->movement.direction, &moby->forward) < 0.707106769f) {
            SetAnim(moby, 0xB);
            FinalBossMovement_MatchLowerToUpper__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(&state->movement, moby, &D_L30_0025D9C0);
        }
    }
}

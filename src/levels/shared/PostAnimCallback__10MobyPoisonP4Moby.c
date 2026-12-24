/* PostAnimCallback__10MobyPoisonP4Moby -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the poison on a moby for one frame: smoke rises from a random bone, the
 * moby is tinted and hurt, and the player who poisoned it earns experience.
 * The effect ends when the damage kills the moby.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source); /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10];
    float health;                   /* 0x274 */
} PLAYER;

typedef struct MobyPoison {
    char pad_00[0x10];
    float emitted;                  /* 0x10 */
    float damage;                   /* 0x14 */
    int strength;                   /* 0x18 */
    unsigned int gadget;            /* 0x1C */
    PLAYER *player;                 /* 0x20 */
    int timeLeft;                   /* 0x24 */
    Moby *moby;                     /* 0x28 */
} MobyPoison;

typedef struct SmokeConfig SmokeConfig;

typedef struct SmokeConeEmitter {
    const MATRIX4 *matrix;          /* 0x00 */
    float coneAngle;                /* 0x04 */
    const SmokeConfig *config;      /* 0x08 */
} SmokeConeEmitter;

/* Particles go either to a numbered system or to a private group. */
typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    int isGroup;                    /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern const VEC4 g_zeroVec4;
extern int D_L03_00297460;
extern const SmokeConfig D_L03_002D8DB8;

extern int rand(void);
extern float floorf(float x);
extern int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag1, int flag2);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(PAR_SystemIdOrGroup *system,
    const SmokeConeEmitter *emitter, int wanted, float age, float step);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

/* Emits the whole particles that are due and keeps the fraction for the next frame. */
static __inline__ void EmitSmoke(int system, const SmokeConeEmitter *emitter, float *emitted, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emitted;
    float due = before + rate;
    float whole = floorf(due);

    if (whole > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.isGroup = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&target, emitter, (int)whole,
            (1.0f - before) * step, step);
        *emitted = due - whole;
    } else {
        *emitted = due;
    }
}

void PostAnimCallback__10MobyPoisonP4Moby(MobyPoison *self, Moby *moby)
{
    MATRIX4 matrix;
    SmokeConeEmitter emitter;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, RandomBelow(ANIM_GetBoneCount__FPC4Moby(moby)), 1, 0);
    emitter.matrix = &matrix;
    emitter.coneAngle = 5.0f * 3.1415927f / 180.0f;
    emitter.config = &D_L03_002D8DB8;
    EmitSmoke(D_L03_00297460, &emitter, &self->emitted, 1.0f);
    moby->color = 0xFF228800;
    if (moby->flags & 8)
        return;
    if (moby->type == 0 || moby->type->damage == 0)
        return;
    if (moby == g_pActivePlayer.player->moby) {
        GLOBALVARS_ResetBoltMultiplier__Fv();
        g_pActivePlayer.player->health -= self->damage;
    } else {
        int result = self->moby->type->damage(self->moby, self->damage, 0, self->strength, &g_zeroVec4, 0, self->moby);

        if (self->gadget != 0 && self->player != 0)
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(self->player, self->gadget, self->moby, result);
        if (result == 3)
            self->timeLeft = 1;
    }
}

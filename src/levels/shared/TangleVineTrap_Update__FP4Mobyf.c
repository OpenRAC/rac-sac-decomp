/* TangleVineTrap_Update__FP4Mobyf -- 1832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the states of a tangle vine trap: it follows and holds its victim, damages
 * it, awards gadget experience and finally blooms or withers away.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct TangleGrowthConfig TangleGrowthConfig;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir,
                  Moby *source);    /* 0x20 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct TangleVineTrapState {
    Moby *victim;                   /* 0x00 */
    Moby *vine;                     /* 0x04 */
    int level;                      /* 0x08 */
} TangleVineTrapState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    TangleVineTrapState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float amount;                   /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

enum {
    TRAP_GRAB,
    TRAP_SQUEEZE,
    TRAP_CRUSH,
    TRAP_HOLD,
    TRAP_BURST,
    TRAP_RELEASE,
    TRAP_WITHER
};

extern PLAYER *g_pActivePlayer;
extern DamageInfo g_weaponstats_damageInfo[];
extern VEC3 g_zeroVec3;
extern TangleGrowthConfig D_L01_0026CAB0;
extern char D_L01_002A9B80[];
extern char D_L01_002A9B90[];
extern float D_L01_002ADE28[];

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float amount, int type,
    int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void TangleVine_Die__FP4Moby(Moby *moby);
extern void TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(MATRIX4 *matrix, const TangleGrowthConfig *config);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void LoomBloom_Spawn__FPC7MATRIX4P4Moby(const MATRIX4 *matrix, Moby *vine);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return RandomFloat() * range + min;
}

static __inline__ void CopyPosition(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ int DamageWithWeapon(Moby *target, int index, const VEC3 *pos, const VEC3 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float amount;

    type = target->type;
    if (type->damage == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        amount = info->amount;
        break;
    case 2:
        amount = info->amount * 0.5f;
        break;
    default:
        amount = info->amount;
        break;
    }
    return type->damage(target, amount, info->type, info->strength, pos, dir, source);
}

/* Result 3 is the one that earns experience: the hit was fatal. */
static __inline__ int IsKilled(int result)
{
    return result == 3;
}

#define SHOW_HINT_SOMETIMES(text, id)                                     \
    do {                                                                  \
        if (!HUDHELP_IsHelpShowing__Fv() && RandomFloat() < 0.05f) {      \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);     \
        }                                                                 \
    } while (0)

void TangleVineTrap_Update__FP4Mobyf(Moby *self, float dt)
{
    TangleVineTrapState *state = self->state;
    PLAYER *player;
    int level;
    float scale;

    if (state->victim != 0 && !(state->victim->flags & 1) && self->mode != TRAP_RELEASE && self->mode != TRAP_WITHER) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
        self->anim->speed = RandomRange(0.8f, 1.2f);
        self->mode = TRAP_RELEASE;
        state->victim = 0;
    }

    switch (self->mode) {
    case TRAP_GRAB:
        CopyPosition(&self->pos, &state->victim->pos);
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 13.0f / 30.0f) {
            self->mode = TRAP_CRUSH;
            SHOW_HINT_SOMETIMES(D_L01_002A9B80, -0x182);
        }
        break;
    case TRAP_SQUEEZE:
        CopyPosition(&self->pos, &state->victim->pos);
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 11.0f / 30.0f) {
            int result;

            player = g_pActivePlayer;
            result = DamageWithWeapon(state->victim, state->level + 0xE3, &self->pos, 0, self);
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 13, state->victim, result);
            self->mode = TRAP_BURST;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 1.0f / 3.0f);
            self->anim->speed = RandomRange(0.8f, 1.2f);
            TangleVine_Die__FP4Moby(state->vine);
        }
        break;
    case TRAP_CRUSH:
        CopyPosition(&self->pos, &state->victim->pos);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            int result;

            player = g_pActivePlayer;
            level = state->level;
            self->mode = TRAP_HOLD;
            result = DamageWithWeapon(state->victim, level + 0xE3, &self->pos, 0, self);
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 13, state->victim, result);
            if (!IsKilled(result)) {
                if (rand() & 1) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
                } else {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
                }
                self->anim->speed = RandomRange(0.8f, 1.2f);
                self->mode = TRAP_HOLD;
                scale = RandomRange(0.9f, 1.1f);
                self->timer = D_L01_002ADE28[GADGET_GetCurrentPowerLevel__FUi(13)] * scale;
            }
        }
        break;
    case TRAP_HOLD:
        CopyPosition(&self->pos, &state->victim->pos);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            self->mode = TRAP_BURST;
            MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(state->victim, 0.0f, 7, 3, &self->pos,
                                                                                 &g_zeroVec3, self);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->anim->speed = RandomRange(0.8f, 1.2f);
            TangleVine_Die__FP4Moby(state->vine);
        }
        break;
    case TRAP_BURST:
        TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig((MATRIX4 *)self, &D_L01_0026CAB0);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui((MATRIX4 *)self, 0xF76087DE);
        TangleVine_Die__FP4Moby(state->vine);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    case TRAP_RELEASE:
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) > 11.0f / 30.0f) {
            self->mode = TRAP_WITHER;
            if (state->victim != 0) {
                MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(state->victim, 0.0f, 13, 3,
                                                                                     &self->pos, &g_zeroVec3, self);
            }
        }
        /* fall through */
    case TRAP_WITHER:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if ((int)GADGET_GetCurrentPowerLevel__FUi(13) >= 3) {
                LoomBloom_Spawn__FPC7MATRIX4P4Moby((MATRIX4 *)self, state->vine);
            } else {
                TangleVine_Die__FP4Moby(state->vine);
            }
            SHOW_HINT_SOMETIMES(D_L01_002A9B90, -0x190);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}

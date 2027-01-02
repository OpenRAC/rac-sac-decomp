/* KudzuEye_Update__FP4Mobyf -- 1356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the eye of the kudzu boss: its introductions, idle, shielded, stunned and dying
 * modes, then the boss bar, the scale of the model and its colour outside a hit flash.
 * The end of the dying
 * mode asks for the closing movie, or completes the level when it was already won.
 * The new scale is copied through a second local before it reaches the model, as the
 * original code does.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                            /* 0x90 */
    unsigned long long unk_A0_0 : 34;       /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct KudzuEyeState {
    char pad_000[0x15C];
    VEC3 shotDirection;                     /* 0x15C */
    VEC3 shotStart;                         /* 0x168 */
    char pad_174[0x18];
    float stunTimer;                        /* 0x18C */
    float attackTimer;                      /* 0x190 */
    unsigned int attack;                    /* 0x194 */
    char pad_198[4];
    float health;                           /* 0x19C */
    char pad_1A0[4];
    unsigned int flags;                     /* 0x1A4 */
    unsigned char stage;                    /* 0x1A8 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[5];
    ApeObj *object;                         /* 0x4C */
    char pad_50[8];
    KudzuEyeState *state;                   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
    float timer;                            /* 0x70 */
} Moby;

extern int G_levelId;
extern float D_L23_0020C578;                /* the scale of the eye */
extern const AVec3 _10AVec3Const$ONE;

extern void HUDBOSSBAR_SetShieldColor__FUi(unsigned int color);
extern void HUDBOSSBAR_SetShieldGrowRate__Ff(float rate);
extern void HUDBOSSBAR_Refresh__FffUc(float max, float value, unsigned char frames);
extern void HUDBOSSBAR_RefreshShield__FffUc(float max, float value, unsigned char frames);
extern void QwarkBlaster_CreateProjectile__FPC4VEC3T0(const VEC3 *pos, const VEC3 *dir);
extern void KudzuEye_UpdatePhaseOneIntro__FP4Moby(Moby *self);
extern void KudzuEye_UpdatePhaseTwoIntro__FP4Moby(Moby *self);
extern void KudzuEye_UpdatePhase__FP4Moby(Moby *self);
extern void KudzuEye_MovieFinishedCB__FPv(void *context);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void Dirty__6ApeObj(ApeObj *object);
extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

static __inline__ int IsBarShown(KudzuEyeState *state)
{
    return !(unsigned char)(state->flags & 1);
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ void SetUnitScale(ApeObj *object, unsigned char unit)
{
    object->scaled = !unit;
}

/* Notes whether the scale is anything but one. */
static __inline__ void UpdateUnitScale(ApeObj *object, const AVec3 *a, const AVec3 *b, float epsilon)
{
    SetUnitScale(object, IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

void KudzuEye_Update__FP4Mobyf(Moby *self, float dt)
{
    KudzuEyeState *state = self->state;

    HUDBOSSBAR_SetShieldColor__FUi(0xCC000000);
    HUDBOSSBAR_SetShieldGrowRate__Ff(30.0f);
    if (state->flags & 2)
        QwarkBlaster_CreateProjectile__FPC4VEC3T0(&state->shotStart, &state->shotDirection);

    if (self->mode == 1) {
        if (state->stage == 0) {
            KudzuEye_UpdatePhaseOneIntro__FP4Moby(self);
        } else if (state->stage == 1) {
            KudzuEye_UpdatePhaseTwoIntro__FP4Moby(self);
        } else if (state->stage == 2) {
            state->attackTimer = 0.0f;
            state->attack = 0;
            self->mode = 2;
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        KudzuEye_UpdatePhase__FP4Moby(self);
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
    } else if (self->mode == 4) {
        KudzuEye_UpdatePhase__FP4Moby(self);
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 2;
        }
    } else if (self->mode == 5) {
        KudzuEye_UpdatePhase__FP4Moby(self);
        state->stunTimer += 1.0f / 25.0f;
        if (state->stunTimer >= 2.0f) {
            self->timer = 0.0f;
            self->mode = 4;
            self->phase = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, self->timer);
        }
    } else if (self->mode == 6) {
        if (self->phase == 0) {
            self->timer += 2.0f * (1.0f / 25.0f);
            if (self->timer >= 1.0f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.5f, 0, 1, 0.0f);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 0.5f) {
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                if (!IsChallengeWon(G_levelId, 3))
                    VID_MovieRequest__FUibPFPv_vPviT1(3, 1, KudzuEye_MovieFinishedCB__FPv, self, 0, 1);
                else
                    KudzuEye_MovieFinishedCB__FPv(self);
                self->flags |= 0x10;
                return;
            }
        }
    }

    if (IsBarShown(state)) {
        HUDBOSSBAR_Refresh__FffUc(1.0f, state->health, 75);
        if (self->mode == 4)
            HUDBOSSBAR_RefreshShield__FffUc(1.0f, 1.0f, 75);
        else
            HUDBOSSBAR_RefreshShield__FffUc(1.0f, 0.0f, 75);
    }
    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        SetVec(&value, D_L23_0020C578, D_L23_0020C578, D_L23_0020C578);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    if (!MobyColor_IsFlashing__FP4Moby(self))
        self->color = 0xFF807373;
}

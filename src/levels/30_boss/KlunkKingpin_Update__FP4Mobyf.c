/* KlunkKingpin_Update__FP4Mobyf -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the Kingpin suit at its unscaled size: breaks what it touches, updates its
 * states or resets it after its defeat, and shows its health bar over it.
 */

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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct State {
    char pad_00[0x24];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
    int anim;                       /* 0x14 */
} StateMachine;

typedef struct KingpinParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
    struct Moby *home;              /* 0x3C */
} KingpinParams;

typedef struct KingpinState {
    float health;                   /* 0x00 */
    char pad_04[0x1C];
    State waitState;                /* 0x20 */
    StateMachine machine;           /* 0x44 */
    char pad_5C[0x74];
    int timer;                      /* 0xD0 */
    char pad_D4[9];
    signed char healthBar;          /* 0xDD */
} KingpinState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    KingpinParams *params;          /* 0x54 */
    KingpinState *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern int G_levelId;
extern float D_L30_00295D18;

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void Update__12StateMachinef(StateMachine *machine, float elapsed);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void FinalBossFightController_NotifySuitDefeated__FP4Moby(Moby *controller);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int KlunkKingpin_IsOutOfChamber__FP4Moby(Moby *self);
extern int HUD3DHEALTHBAR_Add__FPC4VEC3fff(const VEC3 *pos, float value, float max, float size);
extern void HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(unsigned int bar, const VEC3 *pos, float value, float max, float size);

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    Scale((VEC3 *)&m->row[0], scale);
    Scale((VEC3 *)&m->row[1], scale);
    Scale((VEC3 *)&m->row[2], scale);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void PlayAnim(Moby *self, int anim, float blend)
{
    self->state->machine.anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, 0, 1, 0.0f);
}

static __inline__ float GetMaxHealth(void)
{
    return ENEMYSTATS_GetHealth__FUiUib(0x88D45F7B, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void KlunkKingpin_Update__FP4Mobyf(Moby *self, float elapsed)
{
    KingpinState *state = self->state;

    state->timer--;
    ScaleMatrix(&self->matrix, 1.0f / 1.8f);
    GU_DamageBreakables__FPC4VEC3fUi((VEC3 *)&self->matrix.row[3], 2.0f, 0);

    if (!(self->flags & 8)) {
        Update__12StateMachinef(&state->machine, elapsed);
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        KingpinParams *params = self->params;

        FinalBossFightController_NotifySuitDefeated__FP4Moby(params->controller);
        CopyMatrix(&self->matrix, &params->home->matrix);
        PlayAnim(self, 15, 0.125f);
        self->flags &= ~8;
        state->health = GetMaxHealth();
        SetActiveState__12StateMachineP5State(&state->machine, &state->waitState);
    }

    if (KlunkKingpin_IsOutOfChamber__FP4Moby(self)) {
        VEC3 pos;
        float max;

        Copy(&pos, (VEC3 *)&self->matrix.row[3]);
        pos.y += 1.0f;
        AddScaled(&pos, (VEC3 *)&self->matrix.row[0], 2.0f);
        max = GetMaxHealth();
        if (state->healthBar == -1)
            state->healthBar = HUD3DHEALTHBAR_Add__FPC4VEC3fff(&pos, state->health, max, D_L30_00295D18);
        HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(state->healthBar, &pos, state->health, max, D_L30_00295D18);
    }

    ScaleMatrix(&self->matrix, 1.8f);
}

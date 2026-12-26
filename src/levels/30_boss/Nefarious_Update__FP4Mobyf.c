/* Nefarious_Update__FP4Mobyf -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates Nefarious: breaks what he touches, runs his state machine, moves him
 * back to his start when the defeat animation ends and shows his health bar
 * while he is out of the chamber.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x10];
} StateMachine;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;         /* 0x38 */
    Moby *start;              /* 0x3C */
} NefariousParams;

typedef struct {
    float health;             /* 0x00 */
    char pad_04[0x34];
    StateMachine states;      /* 0x38 */
    char pad_48[0x58 - 0x48];
    int repairCounter;        /* 0x58 */
    char pad_5C[0x89 - 0x5C];
    signed char healthBar;    /* 0x89 */
    char pad_8A[6];
    int field_90;             /* 0x90 */
} NefariousState;

struct Moby {
    MATRIX4 matrix;           /* 0x00, position in row 3 */
    char pad_40[0x54 - 0x40];
    NefariousParams *params;  /* 0x54 */
    NefariousState *state;    /* 0x58 */
    char pad_5C[8];
    int flags;                /* 0x64 */
};

extern int G_levelId;
extern float D_L30_002961B0;
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *controller);
extern void FinalBossFightController_NotifySuitDefeated__FP4Moby(Moby *controller);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);
extern int Nefarious_IsOutOfChamber__FP4Moby(Moby *moby);
extern int HUD3DHEALTHBAR_Add__FPC4VEC3fff(const VEC4 *pos, float health, float maxHealth, float width);
extern void HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(unsigned int id, const VEC4 *pos, float health, float maxHealth,
                                                 float width);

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

static __inline__ void CopyPosition(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ float GetMaxHealth(void)
{
    return ENEMYSTATS_GetHealth__FUiUib(0x985C7186, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int AddHealthBar(const NefariousState *state, const VEC4 *pos)
{
    float health = state->health;
    float maxHealth = GetMaxHealth();

    return HUD3DHEALTHBAR_Add__FPC4VEC3fff(pos, health, maxHealth, D_L30_002961B0);
}

static __inline__ void RefreshHealthBar(const NefariousState *state, const VEC4 *pos)
{
    int id = state->healthBar;
    float health = state->health;
    float maxHealth = GetMaxHealth();

    HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(id, pos, health, maxHealth, D_L30_002961B0);
}

static __inline__ void ResetRepair(Moby *self)
{
    self->state->repairCounter = 3;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
}

void Nefarious_Update__FP4Mobyf(Moby *self, float dt)
{
    NefariousState *state = self->state;
    NefariousParams *params = self->params;

    state->field_90--;
    GU_DamageBreakables__FPC4VEC3fUi(&self->matrix.row[3], 2.0f, 0);
    if (!(self->flags & 8)) {
        Update__12StateMachinef(&state->states, dt);
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        if (FinalBossFightController_GetCurrentSuit__FP4Moby(params->controller) == self) {
            FinalBossFightController_NotifySuitDefeated__FP4Moby(params->controller);
        }
        CopyMatrix(&self->matrix, &params->start->matrix);
        ResetRepair(self);
        self->flags &= ~8;
        state->health = GetMaxHealth();
    }
    if (Nefarious_IsOutOfChamber__FP4Moby(self)) {
        VEC4 pos;

        CopyPosition(&pos, &self->matrix.row[3]);
        pos.y += 1.0f;
        AddScaled(&pos, &self->matrix.row[0], 2.0f);
        if (state->healthBar == -1) {
            state->healthBar = AddHealthBar(state, &pos);
        }
        RefreshHealthBar(state, &pos);
    }
}

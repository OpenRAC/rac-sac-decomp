/* DevCommentary_Update__FP4Mobyf -- 636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Bobs and spins the commentary icon, fades it while the player is close, and
 * offers its commentary text when the player stands in range.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long unk_A0 : 41; /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long unk_A6 : 15;
} ApeObj;

typedef struct DevCommentaryParams {
    float rangeSquared;             /* 0x00 */
} DevCommentaryParams;

/* A direction turned by a fixed angle every frame. */
typedef struct Rotor {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} Rotor;

typedef struct DevCommentaryState {
    Rotor bob;                      /* 0x00 */
    Rotor spin;                     /* 0x08 */
    float promptDelay;              /* 0x10 */
} DevCommentaryState;

/* A tunable constant of the module. */
typedef struct Tunable {
    float value;                    /* 0x00 */
} Tunable;

typedef struct DevCommentaryHelp {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
} DevCommentaryHelp;

extern Tunable D_L31_00248384;
extern Tunable D_L31_00248388;
extern Tunable D_L31_0024838C;
extern Tunable D_L31_00248390;
extern int D_L31_00284EF0[];
extern DevCommentaryHelp D_L31_002850D8[];

extern const Moby *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int id, char *a, char *b, char *c, int d);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void DevCommentary_Update__FP4Mobyf(Moby *self, float dt)
{
    DevCommentaryState *state = self->state;
    DevCommentaryParams *params = self->params;
    const VEC3 *target;
    float dx;
    float dz;
    float distSquared;
    unsigned char alpha;

    {
        float x = state->bob.x * D_L31_00248388.value - state->bob.y * D_L31_00248384.value;
        float y = state->bob.y * D_L31_00248388.value + state->bob.x * D_L31_00248384.value;

        state->bob.x = x;
        state->bob.y = y;
    }
    self->pos.y = LEVEL_GetBackupMobyMatrix__FPC4Moby(self)->pos.y + state->bob.x * 0.1f;

    {
        float x = state->spin.x * D_L31_00248390.value - state->spin.y * D_L31_0024838C.value;
        float y = state->spin.y * D_L31_00248390.value + state->spin.x * D_L31_0024838C.value;

        state->spin.x = x;
        state->spin.y = y;
        self->matrix[2][2] = y;
        self->matrix[0][0] = y;
        self->matrix[0][2] = -x;
        self->matrix[2][0] = x;
    }

    target = GAMETARGET_GetTargetPos__Fv();
    dx = target->x - self->pos.x;
    dz = target->z - self->pos.z;
    distSquared = dx * dx + dz * dz;
    if (distSquared <= 0.25f) {
        self->timer += 2.0f * (1.0f / 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
    } else {
        self->timer -= 2.0f * (1.0f / 25.0f);
        if (self->timer < 0.0f)
            self->timer = 0.0f;
    }

    alpha = MU_LerpColor__FUiUif(0xFF, 0x77, self->timer);
    if (self->object != 0)
        self->object->alpha = alpha;

    state->promptDelay += 1.0f / 25.0f;
    if (state->promptDelay >= 1.0f && distSquared <= params->rangeSquared) {
        HUD_PromptShow__FiPcN21i(0, GetStr__Fi(D_L31_00284EF0[self->mode]), 0, 0, 0);
        if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) {
            DevCommentaryHelp *help = &D_L31_002850D8[self->mode];

            HUDHELP_ForgetHelpWasShown__Fi(help->id);
            HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags, help->unk_0C != 0,
                                         help->unk_0D != 0);
            state->promptDelay = 0.0f;
        }
    }
}

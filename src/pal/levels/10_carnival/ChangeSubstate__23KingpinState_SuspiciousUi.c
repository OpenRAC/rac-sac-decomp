/* ChangeSubstate__23KingpinState_SuspiciousUi -- 744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters a step of the suspicious state: 0 makes the kingpin listen, 2 sends the free
 * guards to search around him and settles a skill point, 3 calls the guards back and
 * leaves one of them behind on the wander curve.
 * The results of the help and message calls are not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct Curve Curve;
typedef struct KingpinParams KingpinParams;
typedef struct GuardGroup GuardGroup;
typedef struct Moby Moby;

/* Progress of the skill points: 1 to 63 while one can still be won, 64 won, 128 lost. */
typedef struct SkillPointTempData {
    unsigned char pad_00[0xC];
    unsigned char field_0C;         /* 0x0C */
    unsigned char pad_0D;
    unsigned char field_0E;         /* 0x0E */
} SkillPointTempData;

typedef struct KingpinVars {
    char pad_00[0x20];
    int anim;                       /* 0x20 */
    char pad_24[0x74];
    unsigned char guardAlive[6];    /* 0x98: one flag per guard */
    unsigned char zone;             /* 0x9E */
} KingpinVars;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45: member count of a group */
    char pad_46[0xE];
    union {
        KingpinParams *kingpin;
        GuardGroup *group;
    } params;                       /* 0x54 */
    KingpinVars *vars;              /* 0x58 */
};

/* The list of a group; its length is the mode byte of the group. */
struct GuardGroup {
    Moby *members[0];               /* 0x00 */
};

struct KingpinParams {
    char pad_00[4];
    Moby *zones;                    /* 0x04 */
    Moby *guards;                   /* 0x08 */
    char pad_0C[0xC];
    Moby *skillZone;                /* 0x18 */
};

typedef struct SuspiciousData {
    int time;                       /* 0x00 */
    unsigned int substate;          /* 0x04 */
    Curve *wanderCurve;             /* 0x08 */
} SuspiciousData;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct KingpinState_Suspicious {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} KingpinState_Suspicious;

typedef struct State {
    char pad_00[4];
} State;

typedef struct PLAYER {
    char pad_000[0xAB8];
    State *state;                   /* 0xAB8 */
    char pad_ABC[0x220];
    State stateCDC;                 /* 0xCDC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern const char D_L10_002AACC0[]; /* "kp_rio_hear" */
extern const char D_L10_002AACD0[]; /* "kp_rio_explore" */
extern const VEC3 D_L10_002AEA98[];

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern void ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(Moby *guard, const VEC3 *pos,
                                                           unsigned int mode, int a, int b);
extern void ExpatGuard_StayBehind__FP4MobyP5Curve(Moby *guard, Curve *curve);
extern void ExpatGuard_RecallGuard__FP4Moby(Moby *guard);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

/* Switches the kingpin to another animation and remembers which one it is. */
static __inline__ void SetAnim(Moby *self, KingpinVars *vars, int anim)
{
    vars->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, 0.1f, 0, 1, 0.0f);
}

void ChangeSubstate__23KingpinState_SuspiciousUi(KingpinState_Suspicious *self, unsigned int substate)
{
    StateMachine *machine = self->machine;
    SuspiciousData *data = machine->data;
    Moby *moby = machine->moby;
    KingpinParams *params = moby->params.kingpin;
    KingpinVars *vars = moby->vars;

    data->substate = substate;
    switch (substate) {
    case 0:
        SetAnim(moby, vars, 7);
        data->time = 0;
        HUDHELP_ForgetHelpWasShown__Fi(-0x1D6);
        SHOW_HELP(D_L10_002AACC0, -0x1D6);
        break;

    case 2: {
        unsigned int count;
        unsigned int i;

        SetAnim(moby, vars, 8);
        data->time = 0;
        count = params->guards->mode;
        for (i = 0; i < count; i++) {
            Moby *guard = params->guards->params.group->members[i];

            if (guard->mode == 0) {
                VEC3 pos;

                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->matrix, &D_L10_002AEA98[i]);
                ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(guard, &pos, 3, 0, 0);
            }
        }
        if (g_skillPointTempData.field_0C > 0 && g_skillPointTempData.field_0C < 64) {
            PLAYER *player = g_pActivePlayer;
            Moby *zone = params->zones->params.group->members[vars->zone];

            if (player->state != &player->stateCDC) {
                g_skillPointTempData.field_0C = 128;
            } else if (params->skillZone == zone) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(26, 0xFF, 3);
                g_skillPointTempData.field_0C = 64;
            }
        }
        break;
    }

    case 3: {
        int leftBehind = 0;
        int i;

        for (i = params->guards->mode - 1; i >= 0; i--) {
            if (vars->guardAlive[i]) {
                Moby *guard = params->guards->params.group->members[i];

                if (guard->mode == 3 || guard->mode == 0) {
                    if (!leftBehind && data->wanderCurve != 0) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x1D8);
                        SHOW_HELP(D_L10_002AACD0, -0x1D8);
                        ExpatGuard_StayBehind__FP4MobyP5Curve(guard, data->wanderCurve);
                        leftBehind = 1;
                    } else {
                        ExpatGuard_RecallGuard__FP4Moby(guard);
                    }
                }
            }
        }
        break;
    }
    }
}

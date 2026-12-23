/* Begin__26KingpinState_CapturedClank -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The Kingpin orders Clank's capture: the alerted guards close in, four gang
 * members appear around the player and the help line is shown.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct GuardGroupParams {
    Moby *guards[4];            /* 0x00 */
} GuardGroupParams;

typedef struct KingpinParams {
    char pad_00[8];
    Moby *guardGroup;           /* 0x08 */
} KingpinParams;

typedef struct KingpinVars {
    char pad_00[0x20];
    int anim;                   /* 0x20 */
    char pad_24[0x74];
    unsigned char guardAlert[4]; /* 0x98 */
} KingpinVars;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    void *params;               /* 0x54 */
    KingpinVars *state;         /* 0x58 */
};

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} KingpinState;

typedef struct PLAYER {
    MATRIX4 matrix;             /* 0x00 */
} PLAYER;

#define TAKE_THEM_HELP -471

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

extern PLAYER *g_pActivePlayer;
extern const char D_L10_002AACE0[];
extern VEC3 D_L10_002AEAF8[4];

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void ExpatGuard_CaptureClank__FP4Moby(Moby *guard);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void HenchbotGangMember_Spawn__FPC4VEC3(const VEC3 *pos);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

static __inline__ unsigned int GuardCount(KingpinParams *params)
{
    return params->guardGroup->mode;
}

static __inline__ Moby *GuardAt(KingpinParams *params, unsigned int i)
{
    GuardGroupParams *group = params->guardGroup->params;

    return group->guards[i];
}

void Begin__26KingpinState_CapturedClank(KingpinState *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->context->moby;
    KingpinVars *vars = moby->state;
    KingpinParams *params = moby->params;
    unsigned int n;
    VEC3 position;

    vars->anim = 10;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.1f, 0, 1, 0.0f);

    if (params->guardGroup != 0) {
        unsigned int i;

        for (i = 0; i < GuardCount(params); i++) {
            if (vars->guardAlert[i]) {
                ExpatGuard_CaptureClank__FP4Moby(GuardAt(params, i));
            }
        }
    }

    for (n = 0; n < 4; n++) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&position, &player->matrix, &D_L10_002AEAF8[n]);
        HenchbotGangMember_Spawn__FPC4VEC3(&position);
    }

    HUDHELP_ForgetHelpWasShown__Fi(TAKE_THEM_HELP);
    SHOW_HELP(D_L10_002AACE0, TAKE_THEM_HELP);
}

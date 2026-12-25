/* Begin__21KingpinState_WalkPath -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the walk along the path. Without a living guard a hint is shown and
 * the other walk speed and animation are chosen. The result of the help call is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct KingpinVars {
    char pad_00[0x20];
    int anim;                       /* 0x20 */
    char pad_24[4];
    VEC3 curvePos;                  /* 0x28 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    KingpinVars *vars;              /* 0x58 */
} Moby;

typedef struct WalkPathData {
    int walkSpeed;                  /* 0x00 */
} WalkPathData;

typedef struct StateMachine {
    char pad_00[0xC];
    WalkPathData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct KingpinState_WalkPath {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} KingpinState_WalkPath;

extern const char D_L10_002AAC98[]; /* "ht_cannot_let" */

extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *self);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

/* Switches the kingpin to another animation and remembers which one it is. */
#define SET_ANIM(moby, vars, id) \
    do { \
        (vars)->anim = (id); \
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, id, 0.1f, 0, 1, 0.0f); \
    } while (0)

void Begin__21KingpinState_WalkPath(KingpinState_WalkPath *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    WalkPathData *data = machine->data;
    KingpinVars *vars = moby->vars;

    CopyVec3(&vars->curvePos, &moby->pos);
    if (Kingpin_GetLivingGuardCount__FP4Moby(moby) == 0) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x15C);
        SHOW_HELP(D_L10_002AAC98, -0x15C);
        data->walkSpeed = 1;
        SET_ANIM(moby, vars, 3);
    } else {
        data->walkSpeed = 0;
        SET_ANIM(moby, vars, 2);
    }
}

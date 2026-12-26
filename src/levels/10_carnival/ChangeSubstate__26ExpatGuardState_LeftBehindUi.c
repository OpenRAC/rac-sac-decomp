/* ChangeSubstate__26ExpatGuardState_LeftBehindUi -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches a guard left behind by the kingpin to a new step: walking to the meeting point, noticing
 * where he stands, being off his guard for a take-down with the matching help, or walking back to
 * his place. When the step with the help is left, the help may be shown again, but not the first
 * time after a guard was taken down.
 * The timer gets the same time with and without the flag at the start of the data: the retail
 * code still loads the flag, and holds the store once.
 */

typedef unsigned int u32;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)

typedef struct LeftBehindData {
    unsigned char field_00;                 /* 0x00 */
    float timer;                            /* 0x04 */
    u32 substate;                           /* 0x08 */
} LeftBehindData;

typedef struct GuardNavigate {
    char pad_00[8];
    int field_08;                           /* 0x08 */
    int field_0C;                           /* 0x0C */
    char pad_10[0xC];
    float speed[3];                         /* 0x1C */
} GuardNavigate;

typedef struct MeetingPoint {
    int f00;
    const VEC3 *pos;                        /* 0x04 */
} MeetingPoint;

typedef struct GuardData {
    char pad_00[0x20];
    int anim;                               /* 0x20 */
    const Moby *kingpin;                    /* 0x24 */
    char pad_28[0x14];
    const MeetingPoint *meeting;            /* 0x3C */
    VEC3 standPos;                          /* 0x40 */
    char pad_4C[4];
    VEC2 followOffset;                      /* 0x50 */
} GuardData;

typedef struct StateContext {
    char pad_00[0xC];
    LeftBehindData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct ExpatGuardState_LeftBehind {
    void *vtable;                           /* 0x00 */
    StateContext *context;                  /* 0x04 */
} ExpatGuardState_LeftBehind;

extern int D_L10_0026D5B4;
extern const char D_L10_002A9ED0[];
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *pos);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

static __inline__ void Set4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

void ChangeSubstate__26ExpatGuardState_LeftBehindUi(ExpatGuardState_LeftBehind *self, u32 substate)
{
    LeftBehindData *data = self->context->data;
    Moby *moby;
    GuardNavigate *navigate;
    GuardData *guard;
    VEC4 pos;

    if (data->substate == substate)
        return;
    moby = self->context->moby;
    navigate = moby->params;
    guard = moby->state;
    if (data->substate == 2) {
        if (--D_L10_0026D5B4 <= 0)
            HUDHELP_ForgetHelpWasShown__Fi(-0xA0);
    }
    data->substate = substate;
    switch (substate) {
    case 1:
        ExpatGuard_BlendToWalk__FP4Moby(moby);
        Copy3(&guard->standPos, POS(moby));
        break;
    case 2:
        navigate->speed[0] = 0.0f;
        navigate->speed[2] = 0.0f;
        navigate->speed[1] = 0.0f;
        navigate->field_08 = 0;
        navigate->field_0C = 0;
        if (data->field_00) {
            data->timer = 12.0f;
        } else {
            data->timer = 12.0f;
        }
        do {
            HUDHELP_showHelp__FPCciUibT3(D_L10_002A9ED0, -0xA0, -1, 1, 0);
        } while (0);
        guard->anim = 18;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 18, 0.3f, 0, 1, 0.0f);
        break;
    case 3:
        Set4(&pos, guard->followOffset.x, 0.0f, guard->followOffset.y, 1.0f);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &guard->kingpin->matrix, &pos);
        ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &pos);
        ExpatGuard_BlendToWalk__FP4Moby(moby);
        break;
    case 0:
        SetPoint(&pos, guard->meeting->pos);
        ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &pos);
        guard->anim = 19;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 19, 0.1f, 0, 1, 0.0f);
        ExpatGuard_BlendToWalk__FP4Moby(moby);
        break;
    }
}

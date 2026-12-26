/* CasinoController_FirstUpdate__FP4Moby -- 752 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the casino controller into the stage that belongs to the continue point the
 * level was entered from: its animation phase, its patrol path and its position.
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

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct GemGuardPatrol {
    char pad_00[0x14];
} GemGuardPatrol;

struct Curve;
struct Navigate;

typedef struct PathPoints {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
} PathPoints;

typedef struct CasinoControllerParams {
    char pad_00[0x38];
    PathPoints *entryPath;          /* 0x38 */
    struct Curve *patrolPath;       /* 0x3C */
    char pad_40[8];
    Moby *endPoint;                 /* 0x48 */
    char pad_4C[0x24];
    Moby *partner;                  /* 0x70 */
    char pad_74[4];
    Moby *partnerPoint;             /* 0x78 */
    char pad_7C[4];
    MATRIX4 *entryCamera;           /* 0x80 */
} CasinoControllerParams;

typedef struct CasinoControllerState {
    unsigned char field_00;         /* 0x00 */
    unsigned char field_01;         /* 0x01 */
    unsigned char field_02;         /* 0x02 */
    unsigned char field_03;         /* 0x03 */
    unsigned char field_04;         /* 0x04 */
    char pad_05[3];
    float field_08;                 /* 0x08 */
    char pad_0C[4];
    unsigned char field_10;         /* 0x10 */
    unsigned char field_11;         /* 0x11 */
    char pad_12[0x5E];
    StateMachine machine;           /* 0x70 */
    State idle;                     /* 0x84 */
    GemGuardPatrol patrol;          /* 0x98 */
} CasinoControllerState;

extern unsigned char D_L13_0025F1D0;
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *id, unsigned char *index);
extern int CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *navigate,
                                                         VEC4 *position, unsigned char *changed,
                                                         unsigned int mask);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void SetPath__15GemGuard_PatrolP5Curve(GemGuardPatrol *patrol, struct Curve *path);
extern void HitPoint__15GemGuard_Patrol(GemGuardPatrol *patrol);
extern void HitEnd__15GemGuard_Patrol(GemGuardPatrol *patrol);

static __inline__ void CopyRow(VEC4 *to, const VEC4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void CopyMatrix(MATRIX4 *to, const MATRIX4 *from)
{
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

static __inline__ void CopyGroundPosition(VEC4 *to, const VEC4 *from)
{
    to->x = from->x;
    to->z = from->z;
}

void CasinoController_FirstUpdate__FP4Moby(Moby *self)
{
    CasinoControllerParams *params = self->params;
    CasinoControllerState *state = self->state;
    MATRIX4 matrix;
    unsigned char index;
    int point;

    LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &index);
    point = index;
    if (point == 0) {
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->entryCamera);
        if (!GADGET_PlayerHasGadget__FUi(0x18) && D_L13_0025F1D0) {
            self->phase = 4;
            state->field_02 = 0;
            state->field_04 = 0;
            state->field_10 = 1;
            state->field_03 = 1;
            state->field_08 = 6.0f;
            CONTROLLER_SetActiveContext__FUi(0x1000);
            state->field_01 = 0;
            state->field_00 = 0;
            CopyGroundPosition(&self->matrix.row[3], params->entryPath->points);
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi((const struct Navigate *)params, &self->matrix.row[3], 0, 4);
        } else {
            if (GADGET_PlayerHasGadget__FUi(0x18) && D_L13_0025F1D0)
                state->field_10 = 0;
            state->field_02 = 2;
            self->phase = 4;
            state->field_03 = 3;
            state->field_01 = 1;
            state->field_00 = 2;
            SetPath__15GemGuard_PatrolP5Curve(&state->patrol, params->patrolPath);
        }
        HitPoint__15GemGuard_Patrol(&state->patrol);
        state->field_11 = 1;
    } else if (point == 1) {
        state->field_02 = 4;
        self->phase = 3;
        state->field_00 = 3;
        state->field_01 = 1;
        SetPath__15GemGuard_PatrolP5Curve(&state->patrol, params->patrolPath);
        HitPoint__15GemGuard_Patrol(&state->patrol);
        state->field_11 = 1;
    } else if (point == 2) {
        state->field_02 = 5;
        self->phase = 3;
        state->field_00 = 4;
        state->field_01 = 1;
        SetPath__15GemGuard_PatrolP5Curve(&state->patrol, params->patrolPath);
        HitEnd__15GemGuard_Patrol(&state->patrol);
        state->field_11 = 1;
    } else {
        /* Only the last two points are left; any other keeps the initial stage. */
        if (point != 3) {
            if (point != 4)
                return;
        }
        state->field_02 = 8;
        self->phase = 3;
        state->field_01 = 3;
        state->field_00 = 11;
        CopyRow(&self->matrix.row[3], &params->endPoint->matrix.row[3]);
        MOBY_Moved__FP4Moby(self);
        SetActiveState__12StateMachineP5State(&state->machine, &state->idle);
        CopyMatrix(&params->partner->matrix, &params->partnerPoint->matrix);
        MOBY_Moved__FP4Moby(params->partner);
        state->field_11 = 0;
    }
}

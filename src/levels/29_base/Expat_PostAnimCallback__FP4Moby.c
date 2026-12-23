/* Expat_PostAnimCallback__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the animation step: updates the state machine and the detection of
 * the player, and fires the laser when a shot is due.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;                            /* 0x00 */
} EffectCallbackManager;

typedef struct AlertData {
    char pad_00[0x34];
} AlertData;

typedef struct ExpatData {
    char pad_00[0x20];
    AlertData alert;                        /* 0x020 */
    StateMachine machine;                   /* 0x054 */
    char pad_5C[0x18];
    int laserState;                         /* 0x074 */
    char pad_78[0x180];
    State death;                            /* 0x1F8 */
    char pad_210[0xA4];
    EffectCallbackManager effects;          /* 0x2B4 */
} ExpatData;

typedef struct ApeObj ApeObj;

typedef struct ExpatParams {
    char pad_00[0x38];
    struct Moby *alertController;           /* 0x38 */
} ExpatParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                         /* 0x4C */
    char pad_50[4];
    ExpatParams *params;                    /* 0x54 */
    ExpatData *state;                       /* 0x58 */
} Moby;

enum {
    LASER_DUE = 1,
    LASER_FIRED = 2
};

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern const void *ExpatShared_GetAlertConfig__Fv(void);
extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *controller,
    Moby *moby, const void *config, AlertData *alert, const MATRIX4 *matrix, unsigned int level);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone,
    int a, int b);
extern void ExpatShared_EmitLaser__FPC4VEC3T0UiUi(const VEC3 *pos, const void *direction, unsigned int color,
    unsigned int flags);

void Expat_PostAnimCallback__FP4Moby(Moby *moby)
{
    ExpatData *data = moby->state;
    ExpatParams *params = moby->params;
    StateMachine *machine = &data->machine;

    PostAnimCallback__12StateMachineP4Moby(machine, moby);
    if (machine->current != &data->death) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(params->alertController, moby,
            ExpatShared_GetAlertConfig__Fv(), &data->alert, &moby->matrix, 2);
    }
    if (data->laserState == LASER_DUE) {
        VEC3 pos;
        MATRIX4 matrix;

        Sync__6ApeObjbT1(moby->object, 0, 1);
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, 20, 1, 0);
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, 13, 1, 0);
        ExpatShared_EmitLaser__FPC4VEC3T0UiUi(&pos, &matrix.row[0], 0xB150C270, 0);
        data->laserState = LASER_FIRED;
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&data->effects, moby);
}

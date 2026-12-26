/* OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what the aliens of the opera share: their place on the navigation mesh, their way of moving and
 * their first target. Fails when the object cannot navigate or there is no target.
 *
 * Both answers to the test of the parent's type store the same slot. The retail code still reads the name
 * of the type and builds the value it was compared with, and holds the store once.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int nameHash;                  /* 0x30 */
} MobyType;

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char targetMode;               /* 0x31 */
} Navigate;

typedef struct NavMeshUserData {
    int mesh;
} NavMeshUserData;

typedef struct OperaSharedExposedData {
    Navigate *navigate;                     /* 0x00 */
    Moby *parent;                           /* 0x04 */
    int unk_08;                             /* 0x08 */
} OperaSharedExposedData;

typedef struct OperaSharedState {
    char pad_00[0x20];
    NavMeshUserData userData;               /* 0x20 */
    OperaSharedExposedData shared;          /* 0x24 */
    unsigned int slot;                      /* 0x30 */
    unsigned int target;                    /* 0x34 */
} OperaSharedState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    OperaSharedState *state;                /* 0x58 */
};

extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern Moby *ENEMYTARGET_GetNextTarget__FPUi(unsigned int *target);

int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data)
{
    OperaSharedState *state = moby->state;

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->userData, &moby->pos);
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(data->navigate, moby, 1, &state->userData))
        return 0;
    data->navigate->targetMode = 3;
    if (!ENEMYTARGET_GetNextTarget__FPUi(&state->target))
        return 0;
    if (state->target == 0xFF)
        return 0;
    if (data->parent->type->nameHash == 0xDF700B4)
        state->slot = 0xFF;
    else
        state->slot = 0xFF;
    state->shared = *data;
    return 1;
}

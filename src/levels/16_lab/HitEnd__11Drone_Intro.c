/* HitEnd__11Drone_Intro -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the drone reaches the end of its entry curve: marks the entry as
 * done, sets its navigation up at the present place and moves it to a valid one.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct NavMeshUserData {
    char pad_00[0x20];
} NavMeshUserData;

typedef struct Navigate {
    char pad_00[0x18];
    int unk_18;                     /* 0x18 */
    char pad_1C[0x15];
    unsigned char mode;             /* 0x31 */
    char pad_32[0x12];
    unsigned char useNavMesh;       /* 0x44 */
} Navigate;

typedef struct DroneState {
    char pad_00[0x34];
    NavMeshUserData navMesh;        /* 0x34 */
    char pad_54[0xA1];
    unsigned char introDone;        /* 0xF5 */
    char pad_F6[2];
    int unk_F8;                     /* 0xF8 */
} DroneState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    DroneState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *nav, Moby *moby,
                                                                       int type, void *data);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos,
                                                         unsigned char *moved,
                                                         unsigned int flags);

void HitEnd__11Drone_Intro(State *self)
{
    Moby *moby = self->machine->moby;
    DroneState *state = moby->state;
    Navigate *nav = moby->params;

    state->introDone = 1;
    nav->unk_18 = state->unk_F8;
    if (nav->useNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navMesh, &moby->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(nav, moby, 1, &state->navMesh);
    }
    nav->mode = 3;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
}

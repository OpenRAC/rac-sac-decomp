/* HitEnd__18AmoeboidSmall_Path -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the small amoeboid back on the navigation mesh after a hit has thrown it off
 * its path, when it navigates at all.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct NavMeshUserData {
    char pad_00[0x10];
} NavMeshUserData;

typedef struct Navigate {
    char pad_00[0x44];
    unsigned char useNavMesh;       /* 0x44 */
} Navigate;

typedef struct SmallState {
    char pad_00[0x54];
    NavMeshUserData navData;        /* 0x54 */
    unsigned char offPath;          /* 0x64 */
} SmallState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    SmallState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *nav, Moby *moby, int type, void *data);

void HitEnd__18AmoeboidSmall_Path(State *self)
{
    Moby *moby = self->machine->moby;
    SmallState *state = moby->state;
    Navigate *nav = moby->params;

    state->offPath = 1;
    if (nav->useNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navData, &moby->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(nav, moby, 1, &state->navData);
    }
}

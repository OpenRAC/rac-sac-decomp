/* HitEnd__13Amoeboid_Path -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the amoeboid back on the navigation mesh after a hit has thrown it off
 * its path, when it navigates at all. The result of the navigation setup is not
 * used.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/HitEnd__18AmoeboidSmall_Path.c.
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
    char pad_00[0x50];
    unsigned char useNavMesh;       /* 0x50 */
} Navigate;

typedef struct AmoeboidState {
    char pad_00[0x54];
    NavMeshUserData navData;        /* 0x54 */
    char pad_64[0x2C];
    unsigned char offPath;          /* 0x90 */
} AmoeboidState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *params;               /* 0x54 */
    AmoeboidState *state;           /* 0x58 */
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
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *nav, Moby *moby, int type, void *data);

void HitEnd__13Amoeboid_Path(State *self)
{
    Moby *moby = self->machine->moby;
    AmoeboidState *state = moby->state;
    Navigate *nav = moby->params;

    state->offPath = 1;
    if (nav->useNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navData, &moby->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(nav, moby, 1, &state->navData);
    }
}

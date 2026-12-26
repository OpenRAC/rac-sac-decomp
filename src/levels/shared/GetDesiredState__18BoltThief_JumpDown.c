/* GetDesiredState__18BoltThief_JumpDown -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the jump until the landing animation is over, then puts the thief
 * back on the navigation mesh and returns the default state.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Navigate {
    char pad_00[0x3C];
    unsigned char unk_3C;             /* +0x3C */
} Navigate;

typedef struct BoltThiefContent {
    char pad_00[0x74];
    int navMeshUserData;              /* +0x74 */
} BoltThiefContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                         /* +0x30 */
    char pad_40[0x14];
    Navigate *navigate;               /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct JumpDownData {
    char pad_00[0xC];
    int phase;                        /* +0x0C */
} JumpDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;               /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
} State;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *userData, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *userData);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__18BoltThief_JumpDown(State *self)
{
    JumpDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    BoltThiefContent *content = moby->content;

    if (data->phase != 3 || !MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return self;

    if (navigate->unk_3C) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navMeshUserData, &moby->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, moby, 1, &content->navMeshUserData);
    }
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &moby->pos, 0, 5);
    return GetDesiredStateDefault__12StateMachine(self->machine);
}

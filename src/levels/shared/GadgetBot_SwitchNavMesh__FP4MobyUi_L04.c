/* GadgetBot_SwitchNavMesh__FP4MobyUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a gadget bot to another navigation mesh and gives its navigation the
 * old target again, at the height of the bot.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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

typedef struct Navigate {
    VEC2 target;                    /* 0x00 */
} Navigate;

typedef struct NavMeshUserData {
    int unk_00;                     /* 0x00 */
} NavMeshUserData;

typedef struct BotState {
    char pad_00[0x1C];
    NavMeshUserData navData;        /* 0x1C */
} BotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    BotState *state;                /* 0x58 */
} Moby;

extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui(NavMeshUserData *data, VEC4 *pos, unsigned int mesh);
extern void NAVMESH_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *pos);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

int GadgetBot_SwitchNavMesh__FP4MobyUi(Moby *self, unsigned int mesh)
{
    Navigate *navigate = self->navigate;
    BotState *state = self->state;
    VEC2 target;
    VEC3 pos;

    target.x = navigate->target.x;
    target.y = navigate->target.y;
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui(&state->navData, &self->pos, mesh);
    NAVMESH_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, &self->pos);
    pos.x = target.x;
    pos.z = target.y;
    pos.y = self->pos.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
    return 1;
}

/* Begin__9ClankPort -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the teleport: resets the step and its timer, spawns the teleport effect
 * on the player and switches the controller context off.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;
struct TeleportConfig;

typedef struct PortState {
    VEC3 pos;                   /* 0x00 */
    int step;                   /* 0x0C */
    float timer;                /* 0x10 */
} PortState;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;          /* 0x260 */
    char pad_264[0x884];
    State idle;                 /* 0xAE8 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    PortState *data;            /* 0x0C */
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct ClankPort {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ClankPort;

extern struct { PLAYER *player; } g_pActivePlayer;
extern struct TeleportConfig D_L01_002AB428;

extern void Teleport_Spawn__FP4MobyPC14TeleportConfig(struct Moby *moby, const struct TeleportConfig *config);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void Begin__9ClankPort(ClankPort *self)
{
    PortState *port = self->machine->data;

    port->timer = 0.8f;
    port->step = 0;
    Teleport_Spawn__FP4MobyPC14TeleportConfig(g_pActivePlayer.player->moby, &D_L01_002AB428);
    CONTROLLER_SetActiveContext__FUi(0);
}

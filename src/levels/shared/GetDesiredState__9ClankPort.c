/* GetDesiredState__9ClankPort -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the port state until its last step is reached, then asks for the
 * player's idle state.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;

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

State *GetDesiredState__9ClankPort(ClankPort *self)
{
    PLAYER *player = self->machine->player;
    PortState *port = self->machine->data;

    if (port->step != 2) {
        return (State *)self;
    }
    return &player->idle;
}

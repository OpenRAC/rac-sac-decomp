/* GetDesiredState__10StrafeBack -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps strafing back while the default choice is the wrapped state and bit 20
 * of the player's field at 0x264 is set; otherwise returns the default choice.
 */

struct State;

typedef struct PLAYER {
    char pad_00[0x264];
    unsigned int abilities;     /* 0x264 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StrafeBack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x10 - 0x08];
    struct State *wrapped;      /* 0x10 */
} StrafeBack;

extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

struct State *GetDesiredState__10StrafeBack(StrafeBack *self)
{
    PLAYER *player = self->machine->player;
    struct State *state = GetDesiredStateDefault__12StateMachine(self->machine);

    if (state != self->wrapped) {
        return state;
    }
    return ((player->abilities >> 20) & 1) ? (struct State *)self : state;
}

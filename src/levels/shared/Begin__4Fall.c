/* Begin__4Fall -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall: the animation continues in step after two of the states and
 * starts from its beginning after any other.
 */

typedef struct State {
    char pad_00[0x10];
} State;

typedef struct StrafeAnimations StrafeAnimations;

typedef struct PLAYER {
    char pad_000[0xAC8];
    State state_AC8;                /* 0xAC8 */
    State state_AD8;                /* 0xAD8 */
    char pad_AE8[0x709];
    unsigned char field_11F1;       /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct Fall {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float time;                     /* 0x0C */
} Fall;

extern const StrafeAnimations D_L01_002AB4B8;
extern void PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(PLAYER *player, const StrafeAnimations *anims);
extern void PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi(PLAYER *player, const StrafeAnimations *anims,
                                                                       unsigned int flags);

void Begin__4Fall(Fall *self)
{
    PLAYER *player = self->machine->player;
    State *previous = self->machine->previous;

    self->time = 0.0f;
    if (previous == &player->state_AC8 || previous == &player->state_AD8)
        PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(self->machine->player, &D_L01_002AB4B8);
    else
        PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi(self->machine->player, &D_L01_002AB4B8, 0x20);
    player->field_11F1 = 0;
}

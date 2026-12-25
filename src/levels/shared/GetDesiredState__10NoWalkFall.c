/* GetDesiredState__10NoWalkFall -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows the fall from the fall state found by the last
 * update; while there is none, checks whether Clank drowns.
 */

typedef struct State {
    void *vtable;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
} State;

typedef struct CLANK {
    char pad_000[0xAE8];
    State walk;                             /* 0x0AE8 */
    char pad_AF0[0x210];
    State drown;                            /* 0x0D00 */
    char pad_D08[0x8];
    State unk_D10;                          /* 0x0D10 */
    char pad_D18[0x10];
    State unk_D28;                          /* 0x0D28 */
    char pad_D30[0x4C1];
    unsigned char fallState;                /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *player;                          /* 0x10 */
} StateMachine;

extern int CanActivate__10ClankDrown(State *self);

State *GetDesiredState__10NoWalkFall(State *self)
{
    CLANK *player = self->machine->player;

    if (player->fallState == 1) {
        return &player->walk;
    } else if (player->fallState == 3) {
        return &player->drown;
    } else if (player->fallState == 2) {
        return &player->unk_D28;
    } else if (player->fallState == 4) {
        return &player->unk_D10;
    }
    if (CanActivate__10ClankDrown(&player->drown)) {
        return &player->drown;
    }
    return self;
}

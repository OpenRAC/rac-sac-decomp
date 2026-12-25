/* GetDesiredState__11FirstPerson -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows first person: the jump when it can start, the
 * state at 0xB8C when first person is left, otherwise first person itself.
 */

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtable;             /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0xAC8];
    State clankJump;                /* 0xAC8 */
    char pad_AD4[0xB8];
    State unk_B8C;                  /* 0xB8C */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern int CanActivate__9ClankJump(State *self);
extern int FIRSTPERSON_CheckExitState__FP6PLAYER(PLAYER *player);

State *GetDesiredState__11FirstPerson(State *self)
{
    PLAYER *player = self->machine->player;
    State *jump = &player->clankJump;

    if (CanActivate__9ClankJump(jump))
        return jump;
    if (FIRSTPERSON_CheckExitState__FP6PLAYER(player))
        return &player->unk_B8C;
    return self;
}

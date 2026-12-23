/* GetDesiredState__19ClankSuperKickBlast -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows from the move the player asked for, or stays in this one.
 */

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct Clank {
    char pad_0000[0xAE8];
    State unk_AE8;                  /* 0x0AE8 */
    char pad_0AF0[0xD00 - 0xAF0];
    State unk_D00;                  /* 0x0D00 */
    char pad_0D08[0xD10 - 0xD08];
    State unk_D10;                  /* 0x0D10 */
    char pad_0D18[0xD28 - 0xD18];
    State unk_D28;                  /* 0x0D28 */
    char pad_0D30[0x11F1 - 0xD30];
    unsigned char requestedMove;    /* 0x11F1 */
} Clank;

typedef struct StateMachine {
    char pad_00[0x10];
    Clank *clank;                   /* 0x10 */
} StateMachine;

State *GetDesiredState__19ClankSuperKickBlast(State *self)
{
    Clank *clank = self->machine->clank;

    if (clank->requestedMove == 1)
        return &clank->unk_AE8;
    if (clank->requestedMove == 3)
        return &clank->unk_D00;
    if (clank->requestedMove == 2)
        return &clank->unk_D28;
    if (clank->requestedMove == 4)
        return &clank->unk_D10;
    return self;
}

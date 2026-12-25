/* GetDesiredState__9ClankJump -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows the jump: the move the player asked for, a double
 * jump, a ledge grab, an aerial attack, or the fall once the jump has ended.
 */

typedef struct Moby Moby;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct Clank {
    char pad_0000[0xB0];
    float verticalSpeed;            /* 0x00B0 */
    char pad_00B4[0x260 - 0xB4];
    Moby *moby;                     /* 0x0260 */
    char pad_0264[0xAD8 - 0x264];
    State doubleJump;               /* 0x0AD8 */
    char pad_0AE0[0xAE8 - 0xAE0];
    State unk_AE8;                  /* 0x0AE8 */
    char pad_0AF0[0xB00 - 0xAF0];
    float field_B00;                /* 0x0B00 */
    char pad_0B04[0xB98 - 0xB04];
    State fall;                     /* 0x0B98 */
    char pad_0BA0[0xBB4 - 0xBA0];
    State ledgeGrab;                /* 0x0BB4 */
    char pad_0BBC[0xCD0 - 0xBBC];
    State aerialAttack;             /* 0x0CD0 */
    char pad_0CD8[0xD00 - 0xCD8];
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

extern int CanActivate__10DoubleJump(State *state);
extern int CanActivate__9LedgeGrab(State *state);
extern int CanActivate__17ClankAerialAttack(State *state);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__9ClankJump(State *self)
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
    if (CanActivate__10DoubleJump(&clank->doubleJump))
        return &clank->doubleJump;
    if (CanActivate__9LedgeGrab(&clank->ledgeGrab))
        return &clank->ledgeGrab;
    if (CanActivate__17ClankAerialAttack(&clank->aerialAttack))
        return &clank->aerialAttack;
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(clank->moby, 1) || clank->verticalSpeed < 0.0f) {
        clank->field_B00 = 2.0f;
        return &clank->fall;
    }
    return self;
}

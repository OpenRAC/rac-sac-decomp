/* GetDesiredState__9QwarkJump -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state to follow a jump: the landing once he is on the way down,
 * or the fall when the animation is over.
 */

typedef struct Moby Moby;

typedef struct StateMachine StateMachine;

typedef struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Qwark {
    char pad_000[0xB0];
    float verticalSpeed;                    /* 0xB0 */
    char pad_0B4[0x260 - 0xB4];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xAE4 - 0x264];
    State fall;                             /* 0xAE4 */
    char pad_AF0[0x18];
    State postJump;                         /* 0xB08 */
} Qwark;

struct StateMachine {
    char pad_00[0xC];
    unsigned char *jumpReleased;            /* 0x0C */
    Qwark *owner;                           /* 0x10 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int CanActivate__13QwarkPostJump(State *self);

State *GetDesiredState__9QwarkJump(State *self)
{
    Qwark *owner = self->machine->owner;

    if (owner->verticalSpeed < 0.0f && CanActivate__13QwarkPostJump(&owner->postJump)) {
        return &owner->postJump;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(owner->moby, 1) || owner->verticalSpeed < 0.0f) {
        return &owner->fall;
    }
    return self;
}

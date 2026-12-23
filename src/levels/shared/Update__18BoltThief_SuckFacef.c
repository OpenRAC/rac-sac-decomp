/* Update__18BoltThief_SuckFacef -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the suction of the thief on and off at fixed times of the animation,
 * then updates the animation.
 */

typedef struct BoltThiefState {
    char pad_00[0xC4];
    int suction;                    /* 0xC4 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x58];
    BoltThiefState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct BoltThief_SuckFace {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} BoltThief_SuckFace;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void Update__12PlayAnimTurnf(BoltThief_SuckFace *self, float dt);

void Update__18BoltThief_SuckFacef(BoltThief_SuckFace *self, float dt)
{
    Moby *moby = self->machine->moby;
    BoltThiefState *state = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time >= 0.73333335f && time <= 1.6666666f)
        state->suction = 2;
    else if (time >= 1.6666666f && time <= 2.1333334f)
        state->suction = 0;
    Update__12PlayAnimTurnf(self, dt);
}

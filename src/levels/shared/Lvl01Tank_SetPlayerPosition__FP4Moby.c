/* Lvl01Tank_SetPlayerPosition__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Early in its attack animation, points the tank at the place where the player is.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct TankOwner {
    char pad_00[0x34];
    VEC3 targetPos;                 /* 0x34 */
} TankOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    TankOwner *owner;               /* 0x0C */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct TankState {
    char pad_000[0x24];
    State *current;                 /* 0x024 */
    char pad_028[0x124];
    State attack;                   /* 0x14C */
} TankState;

typedef struct Moby {
    char pad_00[0x58];
    TankState *state;               /* 0x58 */
} Moby;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *pos);

void Lvl01Tank_SetPlayerPosition__FP4Moby(Moby *self)
{
    TankState *state = self->state;
    State *current = state->current;

    if (current == &state->attack) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(self) < 100.0f)
            ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &current->machine->owner->targetPos);
    }
}

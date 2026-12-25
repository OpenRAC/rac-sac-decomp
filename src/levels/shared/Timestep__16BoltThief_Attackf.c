/* Timestep__16BoltThief_Attackf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the attack timer, which allows new shots when it runs out while
 * the attack is active, and the timer kept in the thief's state.
 */

typedef struct BoltThiefState {
    char pad_00[0xCC];
    float unk_CC;               /* 0xCC */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x58];
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct AttackData {
    float strafe[2];            /* 0x00 */
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
    unsigned char shots;        /* 0x10 */
} AttackData;

struct BoltThief_Attack;

typedef struct StateMachine {
    int unk_00;
    struct BoltThief_Attack *current; /* 0x04 */
    int unk_08;
    AttackData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Attack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    float timer;                /* 0x0C */
} BoltThief_Attack;

void Timestep__16BoltThief_Attackf(BoltThief_Attack *self, float dt)
{
    BoltThiefState *state;

    self->timer -= dt;
    if (self->timer <= 0.0f) {
        self->timer = 0.0f;
        if (self->machine->current == self) {
            self->machine->data->shots = 0;
        }
    }
    state = self->machine->moby->state;
    state->unk_CC -= dt;
    if (state->unk_CC <= 0.0f) {
        state->unk_CC = 0.0f;
    }
}

/* CanActivate__16BoltThief_Patrol -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the thief may patrol: both its moby mode and its own mode are
 * zero.
 */

typedef struct BoltThiefState {
    char pad_00[0x54];
    int mode;                   /* 0x54 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Patrol {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_Patrol;

typedef struct Bool {
    unsigned char value;
} Bool;

int CanActivate__16BoltThief_Patrol(BoltThief_Patrol *self)
{
    Moby *moby = self->machine->moby;
    Bool idle;

    idle.value = 0;
    if (moby->mode == 0) {
        idle.value = moby->state->mode == 0;
    }
    return idle.value;
}

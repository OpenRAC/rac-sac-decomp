/* CanActivate__8BackAway -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy can back away: this is the current state, the shared
 * counter is positive and the target is too close.
 */

typedef struct BackAway BackAway;

typedef struct BackAwayData {
    int unk_00;                 /* 0x00 */
} BackAwayData;

typedef struct StateMachine {
    char pad_00[0x04];          /* 0x00 */
    BackAway *current;          /* 0x04 */
    char pad_08[0x04];          /* 0x08 */
    BackAwayData *data;         /* 0x0C */
} StateMachine;

struct BackAway {
    char pad_00[0x04];          /* 0x00 */
    StateMachine *machine;      /* 0x04 */
};

typedef struct Bool {
    unsigned char value;        /* 0x00 */
} Bool;

extern int TooClose__8BackAway(BackAway *self);

Bool CanActivate__8BackAway(BackAway *self)
{
    StateMachine *machine = self->machine;
    Bool result;

    if (machine->current != self)
        result.value = 0;
    else
        result.value = machine->data->unk_00 > 0 && TooClose__8BackAway(self) != 0;
    return result;
}

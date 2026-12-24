/* CanActivate__18MoveToValidFirePos -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy should move to a firing position: when it already does, it goes
 * on until its timer has run out and the position is valid; otherwise it starts as soon as
 * the position is not valid.
 */

struct Moby;
struct Navigate;
struct FireProjectileLOS;
struct State;
struct MoveToValidFirePos;

typedef struct MoveToValidFirePosConfig {
    float startRange;               /* 0x00 */
    float keepRange;                /* 0x04 */
    float minDot;                   /* 0x08 */
    char pad_0C[8];
    float nearRange;                /* 0x14 */
} MoveToValidFirePosConfig;

typedef struct StateMachine {
    char pad_00[4];
    struct MoveToValidFirePos *current; /* 0x04 */
    char pad_08[4];
    int *timer;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePos {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    struct Navigate *navigate;      /* 0x0C */
    const MoveToValidFirePosConfig *config; /* 0x10 */
    struct FireProjectileLOS *los;  /* 0x14 */
    struct Moby *controller;        /* 0x18 */
    unsigned char *slot;            /* 0x1C */
    struct State *fireState;        /* 0x20 */
    unsigned char skipScreenTest;          /* 0x24 */
} MoveToValidFirePos;

extern int IsPosValid__18MoveToValidFirePosf(MoveToValidFirePos *self, float range);

unsigned char CanActivate__18MoveToValidFirePos(MoveToValidFirePos *self)
{
    StateMachine *machine = self->machine;

    if (machine->current == self) {
        int active = 0;

        if (*machine->timer > 0 || !IsPosValid__18MoveToValidFirePosf(self, self->config->keepRange))
            active = 1;
        return active;
    }
    return IsPosValid__18MoveToValidFirePosf(self, self->config->startRange) ^ 1;
}

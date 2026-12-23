/* Timestep__11AlertNoticef -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the notice state: starts it when the target has been noticed and
 * clears it once the target leaves that alert level.
 */

typedef struct AlertData {
    char pad_00[0x10];
    int level; /* 0x10 */
} AlertData;

typedef struct AlertNoticeTarget {
    AlertData *data; /* 0x00 */
} AlertNoticeTarget;

typedef struct State State;

typedef struct StateVtbl {
    char pad_00[0x50];
    short getId_delta;                 /* 0x50 */
    short getId_index;                 /* 0x52 */
    unsigned int (*getId)(void *self); /* 0x54 */
} StateVtbl;

struct State {
    char pad_00[8];
    StateVtbl *vtbl; /* 0x08 */
};

typedef struct StateMachine {
    char pad_00[4];
    State *current; /* 0x04 */
} StateMachine;

typedef struct AlertNotice {
    char pad_00[4];
    StateMachine *machine;     /* 0x04 */
    char pad_08[4];
    AlertNoticeTarget *target; /* 0x0C */
    char pad_10[4];
    int status;                /* 0x14 */
} AlertNotice;

static __inline__ int IsAtLevel(const AlertNoticeTarget *target, int level)
{
    return target->data->level == level;
}

void Timestep__11AlertNoticef(AlertNotice *self, float dt)
{
    switch (self->status) {
    case 0:
        if (self->target->data->level == 3) {
            State *state = self->machine->current;

            if (state->vtbl->getId((char *)state + state->vtbl->getId_delta) == 0x275141) {
                self->status = 2;
            } else {
                self->status = 1;
            }
        }
        break;
    case 2:
        if (!IsAtLevel(self->target, 3)) {
            self->status = 0;
        }
        break;
    }
}

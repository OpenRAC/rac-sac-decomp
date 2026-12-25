/* ArenaWeightDispenser_Update__FP4Mobyf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a weight dispenser. It forgets the weights that are gone; when none of the three is left
 * it waits 6.5 seconds, then dispenses new ones.
 */

typedef struct Moby Moby;

typedef struct WeightDispenserState {
    Moby *weights[3];               /* 0x00 */
} WeightDispenserState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightDispenserState *state;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

enum { DISPENSER_IDLE = 0, DISPENSER_WAITING = 1 };

extern void ArenaWeightDispenser_Dispense__FP4Moby(Moby *self);

void ArenaWeightDispenser_Update__FP4Mobyf(Moby *self, float dt)
{
    WeightDispenserState *state = self->state;

    self->timer -= dt;
    switch (self->mode) {
    case DISPENSER_IDLE:
        if (state->weights[0] != 0 && (state->weights[0]->flags & 1) == 0) {
            state->weights[0] = 0;
        }
        if (state->weights[1] != 0 && (state->weights[1]->flags & 1) == 0) {
            state->weights[1] = 0;
        }
        if (state->weights[2] != 0 && (state->weights[2]->flags & 1) == 0) {
            state->weights[2] = 0;
        }
        if (state->weights[0] == 0 && state->weights[1] == 0 && state->weights[2] == 0) {
            self->mode = DISPENSER_WAITING;
            self->timer = 6.5f;
        }
        break;
    case DISPENSER_WAITING:
        if (self->timer < 0.0f) {
            ArenaWeightDispenser_Dispense__FP4Moby(self);
            self->mode = DISPENSER_IDLE;
        }
        break;
    }
}

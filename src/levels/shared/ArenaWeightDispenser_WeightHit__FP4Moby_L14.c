/* ArenaWeightDispenser_WeightHit__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * One weight of the dispenser was hit: hits those of its three weights that do not fly yet.
 * The results of the hit handlers are dropped.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef int (*HitFn)(Moby *self, float amount, int type, int strength, const VEC3 *position,
    const VEC3 *direction, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct WeightDispenserState {
    Moby *weights[3];               /* 0x00 */
} WeightDispenserState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightDispenserState *state;    /* 0x58 */
};

void ArenaWeightDispenser_WeightHit__FP4Moby(Moby *self)
{
    WeightDispenserState *state = self->state;

    if (state->weights[0] != 0 && state->weights[0]->mode != 2) {
        state->weights[0]->type->hit(state->weights[0], 0.0f, 1, 1, &self->pos, 0, self);
    }
    if (state->weights[1] != 0 && state->weights[1]->mode != 2) {
        state->weights[1]->type->hit(state->weights[1], 0.0f, 1, 1, &self->pos, 0, self);
    }
    if (state->weights[2] != 0 && state->weights[2]->mode != 2) {
        state->weights[2]->type->hit(state->weights[2], 0.0f, 1, 1, &self->pos, 0, self);
    }
}

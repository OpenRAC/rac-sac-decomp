/* ArenaWeight_SetDispenser__FP4MobyT0ff -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ties an arena weight to its dispenser and sets the height it moves to, relative to where
 * it is now, and the angle that turns its flight.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct WeightState {
    Moby *dispenser;                /* 0x00 */
    float targetHeight;             /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    VEC3 direction;                 /* 0x14 */
    float flightTime;               /* 0x20 */
    float angle;                    /* 0x24 */
    char pad_28[0x18];
    int sound;                      /* 0x40 */
} WeightState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightState *state;             /* 0x58 */
};

void ArenaWeight_SetDispenser__FP4MobyT0ff(Moby *self, Moby *dispenser, float height, float angle)
{
    WeightState *state = self->state;

    state->dispenser = dispenser;
    state->targetHeight = self->pos.y + height;
    state->angle = angle;
}

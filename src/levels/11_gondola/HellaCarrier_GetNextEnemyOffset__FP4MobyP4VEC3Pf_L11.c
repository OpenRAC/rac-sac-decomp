/* HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the seat of the next enemy in the carrier, in two rows, and a random delay
 * that grows with the number of marked points of the carrier's path.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct HellaCarrierState {
    char pad_00[0x48];
    unsigned int count;             /* 0x48 */
    unsigned int markedPoints;      /* 0x4C */
} HellaCarrierState;

typedef struct Moby {
    char pad_00[0x58];
    HellaCarrierState *state;       /* 0x58 */
} Moby;

extern int rand(void);

/* Random number from 0 to 1. */
static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void HellaCarrier_GetNextEnemyOffset__FP4MobyP4VEC3Pf(Moby *self, VEC3 *offset, float *delay)
{
    HellaCarrierState *state = self->state;
    float maxDelay;

    if (state->count & 1)
        offset->y = 0.9f;
    else
        offset->y = -0.9f;
    offset->z = 0.9f;
    offset->x = state->count * -0.32f + -3.1245f;
    maxDelay = state->markedPoints * 2.0f * 0.75f;
    *delay = maxDelay * RandomFloat();
}

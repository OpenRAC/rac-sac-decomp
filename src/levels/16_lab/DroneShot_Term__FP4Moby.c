/* DroneShot_Term__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the particles that belong to a drone shot.
 */

typedef struct ShotState {
    char pad_00[8];
    void *flare;                            /* 0x08 */
    void *trail[5];                         /* 0x0C */
} ShotState;

typedef struct Moby {
    char pad_00[0x58];
    ShotState *state;                       /* 0x58 */
} Moby;

extern void *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);

#define DESTROY_PARTICLE(particle) \
    do { \
        if ((particle) == g_part_updatingPar) { \
            g_part_updatingPar = 0; \
        } else { \
            PAR_UnitDestroy__FPv(particle); \
        } \
    } while (0)

void DroneShot_Term__FP4Moby(Moby *self)
{
    ShotState *state = self->state;
    unsigned int i;

    if (state->flare != 0) {
        DESTROY_PARTICLE(state->flare);
        state->flare = 0;
    }
    for (i = 0; i < 5; i++) {
        if (state->trail[i] != 0) {
            DESTROY_PARTICLE(state->trail[i]);
            state->trail[i] = 0;
        }
    }
}

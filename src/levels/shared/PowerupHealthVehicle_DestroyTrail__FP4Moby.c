/* PowerupHealthVehicle_DestroyTrail__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the five trail particles of a health pickup and clears their slots.
 * The particle being updated is only released, not destroyed.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PowerupHealthVehicle_DestroySphereParticles__FP4Moby.c.
 */

#define TRAIL_COUNT 5

typedef struct Particle Particle;

typedef struct TrailParams {
    Particle *trail[TRAIL_COUNT];   /* 0x00 */
} TrailParams;

typedef struct Moby {
    char pad_00[0x54];
    TrailParams *params;            /* 0x54 */
} Moby;

extern Particle *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);

#define RELEASE_PARTICLE(slot) do { \
    if ((slot) != 0) { \
        if ((slot) == g_part_updatingPar) g_part_updatingPar = 0; \
        else PAR_UnitDestroy__FPv(slot); \
        (slot) = 0; \
    } \
} while (0)

void PowerupHealthVehicle_DestroyTrail__FP4Moby(Moby *self)
{
    TrailParams *params = self->params;
    unsigned int i;

    for (i = 0; i < TRAIL_COUNT; i++) {
        RELEASE_PARTICLE(params->trail[i]);
    }
}

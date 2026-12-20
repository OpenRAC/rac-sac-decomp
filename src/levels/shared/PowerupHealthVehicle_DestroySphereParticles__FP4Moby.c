/* PowerupHealthVehicle_DestroySphereParticles__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the four particle handles held by the object, clearing the
 * updating-particle global when it refers to one of them.
 *
 * Adapted from rac5-sm-decomp src/levels/06_challax/LEVEL_06_183968.c.
 */

extern void *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);

typedef struct PowerupHealthVehicleFx {
    char pad00[0x20];
    void *h[4];     /* 0x20..0x2C */
} PowerupHealthVehicleFx;

typedef struct PowerupHealthVehicleMoby {
    char pad00[0x54];
    PowerupHealthVehicleFx *fx;    /* 0x54 */
} PowerupHealthVehicleMoby;

#define RELEASE(slot) do { \
    if ((slot) != 0) { \
        if ((slot) == g_part_updatingPar) g_part_updatingPar = 0; \
        else PAR_UnitDestroy__FPv(slot); \
        (slot) = 0; \
    } \
} while (0)

void PowerupHealthVehicle_DestroySphereParticles__FP4Moby(PowerupHealthVehicleMoby *self)
{
    PowerupHealthVehicleFx *fx = self->fx;

    RELEASE(fx->h[0]);
    RELEASE(fx->h[1]);
    RELEASE(fx->h[2]);
    RELEASE(fx->h[3]);
}

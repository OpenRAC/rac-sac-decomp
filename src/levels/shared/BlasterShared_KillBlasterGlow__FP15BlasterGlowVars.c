/* BlasterShared_KillBlasterGlow__FP15BlasterGlowVars -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the eight particles of a blaster glow. The particle being updated is
 * only forgotten, its own update ends it.
 */

typedef struct BlasterGlowVars {
    void *particles[8];             /* 0x00 */
} BlasterGlowVars;

extern void *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *particle);

#define DESTROY_PARTICLE(particle) do { \
    if ((particle) == g_part_updatingPar) \
        g_part_updatingPar = 0; \
    else \
        PAR_UnitDestroy__FPv(particle); \
} while (0)

void BlasterShared_KillBlasterGlow__FP15BlasterGlowVars(BlasterGlowVars *glow)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (glow->particles[i] != 0)
            DESTROY_PARTICLE(glow->particles[i]);
        glow->particles[i] = 0;
    }
}

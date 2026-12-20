/* AcidSplat_Register__Fi16ParticleTextures14DRAW_BlendMode -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds an acid splat particle system from the given texture and blend
 * mode, then registers it with the particle system.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SparkSprite_Register__Fi16ParticleTextures14DRAW_BlendModeb.c.
 */

extern void func_L30_12B588(void *system, int id, int texture, int blend);
extern void PAR_RegisterSystem__FPC10PAR_System(const void *system);

void AcidSplat_Register__Fi16ParticleTextures14DRAW_BlendMode(int id, int texture, int blend)
{
    char system[0x20];

    func_L30_12B588(system, id, texture, blend);
    PAR_RegisterSystem__FPC10PAR_System(system);
}

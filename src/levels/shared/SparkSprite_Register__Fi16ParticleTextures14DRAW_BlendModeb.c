/* SparkSprite_Register__Fi16ParticleTextures14DRAW_BlendModeb -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a spark sprite particle system from the given texture, blend mode
 * and flag, then registers it with the particle system.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_026768.c.
 */

extern void func_L01_164CC8(void *system, int a, int b, int c, int d);
extern void PAR_RegisterSystem__FPC10PAR_System(const void *system);

void SparkSprite_Register__Fi16ParticleTextures14DRAW_BlendModeb(int id, int texture, int blend, int flag)
{
    char system[0x20];

    func_L01_164CC8(system, id, texture, blend, flag);
    PAR_RegisterSystem__FPC10PAR_System(system);
}

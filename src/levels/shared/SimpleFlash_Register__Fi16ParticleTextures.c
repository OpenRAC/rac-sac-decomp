/* SimpleFlash_Register__Fi16ParticleTextures -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a particle system for simple flashes that use the given texture.
 */

typedef struct PAR_System { int words[8]; } PAR_System;

extern void func_L03_17CDB8(PAR_System *system, int owner, int texture);
extern void PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

void SimpleFlash_Register__Fi16ParticleTextures(int owner, int texture)
{
    PAR_System system;

    func_L03_17CDB8(&system, owner, texture);
    PAR_RegisterSystem__FPC10PAR_System(&system);
}

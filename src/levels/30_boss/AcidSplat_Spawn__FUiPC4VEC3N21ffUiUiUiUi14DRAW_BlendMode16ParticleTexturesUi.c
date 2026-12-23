/* AcidSplat_Spawn__FUiPC4VEC3N21ffUiUiUiUi14DRAW_BlendMode16ParticleTexturesUi -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a splat particle system for one material and, when it could be registered,
 * emits a splat with it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PAR_System {
    int unk_00[2];                          /* 0x00 */
    short unk_08;                           /* 0x08 */
    unsigned char flags;                    /* 0x0A */
    char pad_0B[0x15];
} PAR_System;

extern void func_L30_12B588(PAR_System *system, int id, int texture, int blend);
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *system);
extern void AcidSplat_Emit__FiPC4VEC3N21ffUiUiUiUiUi(int system, const VEC3 *pos, const VEC3 *dir, const VEC3 *normal,
    float speed, float size, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e);

void AcidSplat_Spawn__FUiPC4VEC3N21ffUiUiUiUi14DRAW_BlendMode16ParticleTexturesUi(unsigned int id, const VEC3 *pos,
    const VEC3 *dir, const VEC3 *normal, float speed, float size, unsigned int a, unsigned int b, unsigned int c,
    unsigned int d, int blend, int texture, unsigned int e)
{
    PAR_System system;
    int index;

    func_L30_12B588(&system, id, texture, blend);
    system.flags |= 1;
    index = PAR_HackRegisterSystemPostInit__FPC10PAR_System(&system);
    if (index != -1) {
        AcidSplat_Emit__FiPC4VEC3N21ffUiUiUiUiUi(index, pos, dir, normal, speed, size, a, b, c, d, e);
    }
}

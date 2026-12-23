/* SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a flash particle system for the given layer and texture and, when
 * that succeeds, emits one flash from it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PAR_System {
    char pad_00[0xA];
    unsigned char flags;            /* 0x0A */
    char pad_0B[0x15];
} PAR_System;

extern void func_L03_17CDB8(PAR_System *system, int layer, int texture);
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *system);
extern void SimpleFlash_Emit__FiPC4VEC3fUiffUiT1(int system, const VEC3 *pos, float size,
                                                unsigned int color, float fade, float lifetime,
                                                unsigned int flags, const VEC3 *follow);

void SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1(int layer, const VEC3 *pos, float size,
                                                             unsigned int color, float fade,
                                                             float lifetime, unsigned int flags,
                                                             int texture, const VEC3 *follow)
{
    PAR_System system;
    int id;

    func_L03_17CDB8(&system, layer, texture);
    system.flags |= 1;
    id = PAR_HackRegisterSystemPostInit__FPC10PAR_System(&system);
    if (id != -1)
        SimpleFlash_Emit__FiPC4VEC3fUiffUiT1(id, pos, size, color, fade, lifetime, flags, follow);
}

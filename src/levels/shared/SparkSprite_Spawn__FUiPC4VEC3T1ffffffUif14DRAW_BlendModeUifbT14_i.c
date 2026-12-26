/* SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a spark sprite system for a texture and emits one group of sparks
 * from it.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0xA];
    unsigned char flags;    /* 0x0A */
    char pad_0B[0x15];
} PAR_System;

extern void func_L01_164CC8(PAR_System *system, unsigned int texture, unsigned int layer, int blend, int a4);
extern int PAR_HackRegisterSystemPostInit__FPC10PAR_System(const PAR_System *system);
extern void SparkSprite_Emit__FiPC4VEC3T1ffffffUiffi(int system, const VEC3 *pos, const VEC3 *dir, float a3, float a4, float a5,
    float a6, float a7, float a8, unsigned int color, float a10, float a11, int count);

void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int texture, const VEC3 *pos, const VEC3 *dir, float a3,
    float a4, float a5, float a6, float a7, float a8, unsigned int color, float a10, int blend, unsigned int layer, float a13, int a14,
    int a15, int count)
{
    PAR_System system;
    int id;

    func_L01_164CC8(&system, texture, layer, blend, a15);
    system.flags |= 1;
    id = PAR_HackRegisterSystemPostInit__FPC10PAR_System(&system);
    if (id != -1) {
        SparkSprite_Emit__FiPC4VEC3T1ffffffUiffi(id, pos, dir, a3, a4, a5, a6, a7, a8, color, a10, a13, count);
    }
}

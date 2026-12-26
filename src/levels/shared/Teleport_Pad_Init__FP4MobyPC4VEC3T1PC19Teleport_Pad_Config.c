/* Teleport_Pad_Init__FP4MobyPC4VEC3T1PC19Teleport_Pad_Config -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the effects of a teleport pad: the glow, and a number of sparks that rise one
 * after the other, five frames apart.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Teleport_Pad_Config {
    char pad_00[0x14];
    unsigned int sparkCount;                /* 0x14 */
} Teleport_Pad_Config;

struct Moby;

extern void func_L01_12DD70(struct Moby *owner, const Teleport_Pad_Config *config, const VEC3 *pos, const VEC3 *dir);
extern void func_L01_12DE98(struct Moby *owner, const Teleport_Pad_Config *config, const VEC3 *pos, const VEC3 *dir,
    unsigned int delay);

void Teleport_Pad_Init__FP4MobyPC4VEC3T1PC19Teleport_Pad_Config(struct Moby *owner, const VEC3 *pos, const VEC3 *dir,
    const Teleport_Pad_Config *config)
{
    unsigned int i;

    func_L01_12DD70(owner, config, pos, dir);
    for (i = 0; i < config->sparkCount; i++) {
        func_L01_12DE98(owner, config, pos, dir, i * 5);
    }
}

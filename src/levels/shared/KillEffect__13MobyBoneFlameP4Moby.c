/* KillEffect__13MobyBoneFlameP4Moby -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the flame effect as dead and decrements the count of active flames.
 */

typedef struct MobyBoneFlame {
    char pad_00[0x2C];
    int active;                     /* 0x2C */
} MobyBoneFlame;

typedef struct FlameCount {
    int active;
} FlameCount;

extern FlameCount D_L07_0025C6F4;

void KillEffect__13MobyBoneFlameP4Moby(MobyBoneFlame *self)
{
    self->active = 0;
    D_L07_0025C6F4.active--;
}

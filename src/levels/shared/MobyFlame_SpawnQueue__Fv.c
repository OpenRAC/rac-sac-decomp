/* MobyFlame_SpawnQueue__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns every flame queued since the last call and empties the queue.
 */

typedef struct MobyFlameSpawn {
    void *moby;                     /* 0x00 */
    void *config;                   /* 0x04 */
    float dist;                     /* 0x08 */
    unsigned int flags;             /* 0x0C */
    void *player;                   /* 0x10 */
    int strength;                   /* 0x14 */
} MobyFlameSpawn;

extern unsigned int D_L01_0026CEE4;
extern MobyFlameSpawn D_L01_003B30A8[];
extern char G_mobyFlameDefaultEffect[];
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    void *moby, const void *config, float dist, unsigned int flags, void *player, int strength,
    int b, const void *effect, const void *offset);

void MobyFlame_SpawnQueue__Fv(void)
{
    unsigned int i;

    for (i = 0; i < D_L01_0026CEE4; i++) {
        MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
            D_L01_003B30A8[i].moby, D_L01_003B30A8[i].config, D_L01_003B30A8[i].dist,
            D_L01_003B30A8[i].flags, D_L01_003B30A8[i].player, D_L01_003B30A8[i].strength,
            1, G_mobyFlameDefaultEffect, 0);
    }
    D_L01_0026CEE4 = 0;
}

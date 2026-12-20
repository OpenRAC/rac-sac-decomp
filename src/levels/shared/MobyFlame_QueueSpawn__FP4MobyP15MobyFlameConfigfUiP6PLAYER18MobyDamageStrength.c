/* MobyFlame_QueueSpawn__FP4MobyP15MobyFlameConfigfUiP6PLAYER18MobyDamageStrength -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a 24-byte spawn record to a 12-entry table while there is room.
 *
 * Follows the bounded-append pattern of rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_079AD8.c.
 */

typedef struct MobyFlameSpawn {
    void *moby;          /* 0x00 */
    void *config;        /* 0x04 */
    float dist;          /* 0x08 */
    unsigned int flags;  /* 0x0C */
    void *player;        /* 0x10 */
    int strength;        /* 0x14 */
} MobyFlameSpawn;

extern unsigned int D_L01_0026CEE4;
extern MobyFlameSpawn D_L01_003B30A8[];

void MobyFlame_QueueSpawn__FP4MobyP15MobyFlameConfigfUiP6PLAYER18MobyDamageStrength(void *moby, void *config, float dist, unsigned int flags, void *player, int strength)
{
    unsigned int n = D_L01_0026CEE4;

    if (n >= 12) {
        return;
    }
    D_L01_0026CEE4 = n + 1;
    D_L01_003B30A8[n].moby = moby;
    D_L01_003B30A8[n].config = config;
    D_L01_003B30A8[n].dist = dist;
    D_L01_003B30A8[n].flags = flags;
    D_L01_003B30A8[n].player = player;
    D_L01_003B30A8[n].strength = strength;
}

/* NinjaSpawner_HeyMakeMeANinja__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a ninja at the position of the spawner.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

extern void ZillaBotNinja_Spawn__FP4VEC3bT1(VEC3 *pos, int a, int b);

void NinjaSpawner_HeyMakeMeANinja__FP4Moby(Moby *moby)
{
    ZillaBotNinja_Spawn__FP4VEC3bT1(&moby->pos, 0, 0);
}

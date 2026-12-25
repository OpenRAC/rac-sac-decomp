/* DamPlaneGas_UpdateEmitter__FPC4VEC4 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns gas at regular distances between the last spawn point and the emitter.
 * The spawn position is cleared before both of its components are set, and it is copied
 * before it is passed on, as in the retail code.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

extern float D_L27_0020BA44;        /* x of the next gas cloud */
extern const float D_L27_00242A20;  /* distance between two clouds */

extern void DamPlaneGas_Spawn__FP4VEC2(VEC2 *pos);

void DamPlaneGas_UpdateEmitter__FPC4VEC4(const VEC4 *pos)
{
    float spacing = D_L27_00242A20;
    float distance = pos->x - D_L27_0020BA44;
    unsigned int count = (unsigned int)(distance / spacing);
    unsigned int i;

    for (i = 0; i < count; i++) {
        VEC2 spawn;

        spawn = (VEC2){ D_L27_0020BA44, pos->z };
        DamPlaneGas_Spawn__FP4VEC2(&spawn);
        D_L27_0020BA44 += spacing;
    }
}

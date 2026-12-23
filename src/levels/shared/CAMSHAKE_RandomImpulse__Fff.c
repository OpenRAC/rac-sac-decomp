/* CAMSHAKE_RandomImpulse__Fff -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the camera shake in a random direction, with a random strength between the
 * two given values.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

extern VEC3 D_L01_0031A65C;
extern int rand(void);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float seedA, float seedB);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void CAMSHAKE_RandomImpulse__Fff(float min, float max)
{
    VEC3 dir;
    float seedA = rand();
    float seedB = rand();
    float range = max - min;
    float strength;

    MU_RandSeedDirectionVec3__FP4VEC3ff(&dir, seedA, seedB);
    strength = min + range * (rand() * (1.0f / 2147483648.0f));
    AddScaled(&D_L01_0031A65C, &dir, strength);
}

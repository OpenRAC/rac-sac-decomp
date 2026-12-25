/* CorrectEndianDirectionalLight__FR16DirectionalLight -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps a directional light: the 32-bit field after its
 * direction, then the direction.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DirectionalLight {
    VEC4 direction;                 /* 0x00 */
    unsigned int unk_10;            /* 0x10 */
} DirectionalLight;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(unsigned int *field)
{
    const unsigned char *p = (const unsigned char *)field;
    unsigned int first = p[0];
    unsigned int second = p[1];
    unsigned int third = p[2];
    unsigned int fourth = p[3];
    union Word32 w;

    w.bytes.b3 = first;
    w.bytes.b2 = second;
    w.bytes.b1 = third;
    w.bytes.b0 = fourth;
    *field = w.value;
}

extern void CorrectEndianVec4__FR4VEC4(VEC4 *v);

void CorrectEndianDirectionalLight__FR16DirectionalLight(DirectionalLight *light)
{
    Reverse32(&light->unk_10);
    CorrectEndianVec4__FR4VEC4(&light->direction);
}

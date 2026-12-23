/* CorrectEndianMGDPrimSphere__FR14MGD_PrimSphere -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps a model collision sphere: its center and its radius.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MGD_PrimSphere {
    VEC3 center;                  /* 0x00 */
    float radius;                 /* 0x0C */
} MGD_PrimSphere;

extern void CorrectEndianVec3__FR4VEC3(void *);

typedef union EndianWord {
    unsigned int word;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
} EndianWord;

static __inline__ void EndianSwap(void *value)
{
    const unsigned char *in = value;
    unsigned int first = in[0];
    unsigned int second = in[1];
    unsigned int third = in[2];
    unsigned int fourth = in[3];
    EndianWord out;

    out.bytes.b3 = first;
    out.bytes.b2 = second;
    out.bytes.b1 = third;
    out.bytes.b0 = fourth;
    *(unsigned int *)value = out.word;
}

void CorrectEndianMGDPrimSphere__FR14MGD_PrimSphere(MGD_PrimSphere *self)
{
    CorrectEndianVec3__FR4VEC3(&self->center);
    EndianSwap(&self->radius);
}

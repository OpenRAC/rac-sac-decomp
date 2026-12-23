/* CorrectEndianSpringV4__FR9SPRING_V4 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the byte order of a four-component spring: three vectors and the three
 * 32-bit parameters behind them.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct SPRING_V4 {
    VEC4 vectors[3];                        /* 0x00 */
    unsigned int params[3];                 /* 0x30 */
};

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
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

extern void CorrectEndianVec4__FR4VEC4(VEC4 *v);

void CorrectEndianSpringV4__FR9SPRING_V4(struct SPRING_V4 *spring)
{
    CorrectEndianVec4__FR4VEC4(&spring->vectors[0]);
    CorrectEndianVec4__FR4VEC4(&spring->vectors[1]);
    CorrectEndianVec4__FR4VEC4(&spring->vectors[2]);
    Reverse32(&spring->params[0]);
    Reverse32(&spring->params[1]);
    Reverse32(&spring->params[2]);
}

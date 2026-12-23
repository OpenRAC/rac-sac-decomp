/* CorrectEndianColFileHeader__FR13ColFileHeader -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the collision file header: its eight words, three vectors and bounding sphere.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Sphere {
    float pos[3];
    float radius;
} Sphere;

struct ColFileHeader {
    char pad_00[4];
    unsigned int field_04[8]; /* 0x04 */
    VEC3 field_24;            /* 0x24 */
    VEC3 field_30;            /* 0x30 */
    VEC3 field_3C;            /* 0x3C */
    Sphere sphere;            /* 0x48 */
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

extern void CorrectEndianVec3__FR4VEC3(VEC3 *v);
extern void CorrectEndianSphere__FR6Sphere(Sphere *sphere);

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

void CorrectEndianColFileHeader__FR13ColFileHeader(struct ColFileHeader *header)
{
    Reverse32(&header->field_04[0]);
    Reverse32(&header->field_04[1]);
    Reverse32(&header->field_04[2]);
    Reverse32(&header->field_04[3]);
    Reverse32(&header->field_04[4]);
    Reverse32(&header->field_04[5]);
    Reverse32(&header->field_04[6]);
    Reverse32(&header->field_04[7]);
    CorrectEndianVec3__FR4VEC3(&header->field_24);
    CorrectEndianVec3__FR4VEC3(&header->field_30);
    CorrectEndianVec3__FR4VEC3(&header->field_3C);
    CorrectEndianSphere__FR6Sphere(&header->sphere);
}

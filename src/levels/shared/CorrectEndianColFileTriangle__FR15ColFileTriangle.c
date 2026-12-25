/* CorrectEndianColFileTriangle__FR15ColFileTriangle -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps a collision triangle: four 16-bit fields, four planes and a last
 * 32-bit field.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct Plane {
    float x, y, z, d;
} Plane;

typedef struct ColFileTriangle {
    unsigned short index[3];        /* 0x00 */
    unsigned short unk_06;          /* 0x06 */
    Plane plane;                    /* 0x08 */
    Plane edge[3];                  /* 0x18 */
    unsigned int tag;               /* 0x48 */
} ColFileTriangle;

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

union Half16 {
    unsigned short value;
    struct {
        unsigned char b0;
        unsigned char b1;
    } bytes;
};

static __inline__ void Reverse16(unsigned short *field)
{
    union Half16 h;
    unsigned char *p = (unsigned char *)field;

    h.bytes.b1 = p[0];
    h.bytes.b0 = p[1];
    *field = h.value;
}

extern void CorrectEndianPlane__FR5Plane(Plane *plane);

void CorrectEndianColFileTriangle__FR15ColFileTriangle(ColFileTriangle *triangle)
{
    Reverse16(&triangle->index[0]);
    Reverse16(&triangle->index[1]);
    Reverse16(&triangle->index[2]);
    Reverse16(&triangle->unk_06);
    CorrectEndianPlane__FR5Plane(&triangle->plane);
    CorrectEndianPlane__FR5Plane(&triangle->edge[0]);
    CorrectEndianPlane__FR5Plane(&triangle->edge[1]);
    CorrectEndianPlane__FR5Plane(&triangle->edge[2]);
    Reverse32(&triangle->tag);
}

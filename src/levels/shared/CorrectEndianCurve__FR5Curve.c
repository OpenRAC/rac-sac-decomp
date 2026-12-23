/* CorrectEndianCurve__FR5Curve -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of the five words and the halfword of a curve.
 */

typedef struct Curve {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    unsigned int field_0C;          /* 0x0C */
    unsigned int field_10;          /* 0x10 */
    unsigned short field_14;        /* 0x14 */
} Curve;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

union Half16 {
    unsigned short value;
    struct {
        unsigned char b0;
        unsigned char b1;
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

static __inline__ void Reverse16(unsigned short *field)
{
    union Half16 h;
    unsigned char *p = (unsigned char *)field;

    h.bytes.b1 = p[0];
    h.bytes.b0 = p[1];
    *field = h.value;
}

void CorrectEndianCurve__FR5Curve(Curve *curve)
{
    Reverse32(&curve->field_00);
    Reverse32(&curve->field_04);
    Reverse32(&curve->field_08);
    Reverse32(&curve->field_0C);
    Reverse32(&curve->field_10);
    Reverse16(&curve->field_14);
}

/* CorrectEndianMoby__FR4Moby -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of a moby: its matrix, pointers, words, bit field and draw flags.
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct MobyAnimSet;

struct Moby {
    MATRIX4 matrix;              /* 0x00 */
    unsigned int type;           /* 0x40 */
    char pad_44[4];
    struct MobyAnimSet *animSet; /* 0x48 */
    char pad_4C[4];
    unsigned int *field_50;      /* 0x50 */
    unsigned int params;         /* 0x54 */
    void *state;                 /* 0x58 */
    unsigned int field_5C;       /* 0x5C */
    unsigned int field_60;       /* 0x60 */
    unsigned int flags;          /* 0x64 */
    unsigned int field_68;       /* 0x68 */
    unsigned int color;          /* 0x6C */
    unsigned int target;         /* 0x70 */
    unsigned short drawFlags;    /* 0x74 */
    char pad_76[6];
    unsigned int field_7C;       /* 0x7C */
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

extern void CorrectEndianMatrix__FR7MATRIX4(MATRIX4 *matrix);
extern void ApeEndianSwap__H1Z11MobyAnimSet_RPX01_v(struct MobyAnimSet **p);
extern void ApeEndianSwap__H1ZUi_RPX01_v(unsigned int **p);
extern void ApeEndianSwap__H1Zv_RPX01_v(void **p);
extern void CorrectEndian32BitField__FRUi(unsigned int *field);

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

union Word16 {
    unsigned short value;
    struct {
        unsigned short b0 : 8;
        unsigned short b1 : 8;
    } bytes;
};

static __inline__ void Reverse16(unsigned short *field)
{
    union Word16 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b1 = p[0];
    w.bytes.b0 = p[1];
    *field = w.value;
}

void CorrectEndianMoby__FR4Moby(struct Moby *moby)
{
    CorrectEndianMatrix__FR7MATRIX4(&moby->matrix);
    Reverse32(&moby->type);
    ApeEndianSwap__H1Z11MobyAnimSet_RPX01_v(&moby->animSet);
    ApeEndianSwap__H1ZUi_RPX01_v(&moby->field_50);
    Reverse32(&moby->params);
    ApeEndianSwap__H1Zv_RPX01_v(&moby->state);
    Reverse32(&moby->field_5C);
    Reverse32(&moby->field_60);
    CorrectEndian32BitField__FRUi(&moby->flags);
    Reverse32(&moby->field_68);
    Reverse32(&moby->color);
    Reverse32(&moby->target);
    Reverse16(&moby->drawFlags);
    Reverse32(&moby->field_7C);
}

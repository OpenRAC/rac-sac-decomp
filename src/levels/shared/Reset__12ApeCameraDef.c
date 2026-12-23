/* Reset__12ApeCameraDef -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a camera definition: empties its bounding box, zeroes its sphere
 * and state words, and sets its matrix to the identity.
 */

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct ApeCameraDef {
    char base[0x10];                /* 0x00 */
    AVec3 bounds[2];                /* 0x10 */
    float sphere[4];                /* 0x30 */
    unsigned char unk_40;           /* 0x40 */
    char pad_41[0x1F];
    unsigned int unk_60;            /* 0x60 */
    unsigned int unk_64;            /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    unsigned int unk_6C;            /* 0x6C */
    AMtx matrix;                    /* 0x70 */
    int unk_B0;                     /* 0xB0 */
} ApeCameraDef;

extern const AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern const AMtx _9AMtxConst$IDENTITY;

extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);

/* Copies a four-float vector. */
static __inline__ void CopyVec4(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

/* Copies a matrix, one row at a time. */
static __inline__ void CopyMtx(AMtx *out, const AMtx *in)
{
    u128 row0 = in->row[0];
    u128 row1 = in->row[1];
    u128 row2 = in->row[2];
    u128 row3 = in->row[3];

    out->row[0] = row0;
    out->row[1] = row1;
    out->row[2] = row2;
    out->row[3] = row3;
}

void Reset__12ApeCameraDef(ApeCameraDef *self)
{
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->unk_60 = 0;
    self->unk_64 = 0;
    self->unk_40 = 0;
    self->unk_68 = 0;
    self->unk_6C = 0;
    CopyMtx(&self->matrix, &_9AMtxConst$IDENTITY);
    self->unk_B0 = 0;
}

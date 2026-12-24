/* GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the pair of matrix keys around a time, starting from the given key, and
 * interpolates their rotation parts. Returns the index of the later key.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AMtx {
    u128 row[4];                    /* 0x00 */
    float m[4][4];
} AMtx;

typedef struct MatrixKey {
    float time;                     /* 0x00 */
    AMtx value;                     /* 0x10 */
} MatrixKey;

typedef struct ApeAnimKeyStream {
    char pad_00[0x10];
    unsigned int keyCount;          /* 0x10 */
    MatrixKey *keys;                 /* 0x14 */
} ApeAnimKeyStream;

static __inline__ float KeyTime(const MatrixKey *key)
{
    return key->time;
}

static __inline__ unsigned int FindKey(const ApeAnimKeyStream *stream, const MatrixKey *keys,
                                       unsigned int key, float *time, float *elapsed, float *ratio)
{
    while (1) {
        if (key != 0 && *time < KeyTime(&keys[key])) {
            key--;
        } else {
            break;
        }
    }
    while (1) {
        if (key < stream->keyCount - 1 && KeyTime(&keys[key]) <= *time) {
            key++;
        } else {
            break;
        }
    }
    if (KeyTime(&keys[key]) < *time) {
        *time = KeyTime(&keys[key]);
    }
    *elapsed = *time - KeyTime(&keys[key - 1]);
    *ratio = *elapsed / (KeyTime(&keys[key]) - KeyTime(&keys[key - 1]));
    return key;
}

extern const AMtx _9AMtxConst$IDENTITY;

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0];
    u128 row1 = src->row[1];
    u128 row2 = src->row[2];
    u128 row3 = src->row[3];

    dst->row[0] = row0;
    dst->row[1] = row1;
    dst->row[2] = row2;
    dst->row[3] = row3;
}

static __inline__ float *Row(AMtx *mtx, int i)
{
    return mtx->m[i];
}

static __inline__ const float *ConstRow(const AMtx *mtx, int i)
{
    return mtx->m[i];
}

/* Interpolates the rotation part of two matrices. */
static __inline__ void Lerp(AMtx *out, const AMtx *from, const AMtx *to, float ratio)
{
    int i;
    int j;

    CopyMtx(out, &_9AMtxConst$IDENTITY);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            Row(out, i)[j] = ConstRow(from, i)[j] * (1.0f - ratio) + ConstRow(to, i)[j] * ratio;
        }
    }
}

unsigned int GetKeyMatrix__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key,
                                                                      float time, AMtx *out)
{
    MatrixKey *keys = stream->keys;
    float elapsed;
    float ratio;

    key = FindKey(stream, keys, key, &time, &elapsed, &ratio);
    Lerp(out, &keys[key - 1].value, &keys[key].value, ratio);
    return key;
}

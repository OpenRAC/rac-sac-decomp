/* __7ApeBoneRC10ApeBoneDefP4AMtxT2P5AVec3 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bone constructor: records the bone definition and the two matrix and
 * vector slots, inverts the definition matrix into a local, and copies that
 * inverse into both matrix slots.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 r0;            /* 0x00 */
    u128 r1;            /* 0x10 */
    u128 r2;            /* 0x20 */
    u128 r3;            /* 0x30 */
} AMtx;

struct ApeBone {
    const void *def;        /* 0x00 */
    AMtx *matrixA;          /* 0x04 */
    AMtx *matrixB;          /* 0x08 */
    void *vector;           /* 0x0C */
};

extern void Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);

struct ApeBone *__7ApeBoneRC10ApeBoneDefP4AMtxT2P5AVec3(struct ApeBone *self, const void *def,
    AMtx *matrixA, AMtx *matrixB, void *vector)
{
    AMtx inverse;

    self->def = def;
    self->matrixA = matrixA;
    self->matrixB = matrixB;
    self->vector = vector;
    Inv__4AMtxRC4AMtx(&inverse, (const AMtx *)def);
    {
        u128 *src = (u128 *)&inverse;
        u128 *dst = (u128 *)self->matrixA;
        u128 t0 = src[0];
        u128 t1 = src[1];
        u128 t2 = src[2];
        u128 t3 = src[3];

        dst[0] = t0;
        dst[1] = t1;
        dst[2] = t2;
        dst[3] = t3;
    }
    {
        u128 *src = (u128 *)&inverse;
        u128 *dst = (u128 *)self->matrixB;
        u128 t0 = src[0];
        u128 t1 = src[1];
        u128 t2 = src[2];
        u128 t3 = src[3];

        dst[0] = t0;
        dst[1] = t1;
        dst[2] = t2;
        dst[3] = t3;
    }
    return self;
}

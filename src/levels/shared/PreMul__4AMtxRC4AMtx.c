/* PreMul__4AMtxRC4AMtx -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies this matrix by another one placed on its left, working from a
 * copy, and returns this matrix. The pointer returned by the inner call is
 * not used.
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct {
    AVec3 row[4];
} AMtx;

extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);

AMtx *PreMul__4AMtxRC4AMtx(AMtx *self, const AMtx *left)
{
    AMtx copy = *self;

    Mul__4AMtxRC4AMtxT1(self, left, &copy);
    return self;
}

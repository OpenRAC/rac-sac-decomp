/* InvMul33__5AVec3RC4AMtx -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the inverse of the rotation part of a matrix to this vector in place.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

extern AVec3 *InvMul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *v, const AMtx *m);

AVec3 *InvMul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *m)
{
    AVec3 v = *self;

    return InvMul33__5AVec3RC5AVec3RC4AMtx(self, &v, m);
}

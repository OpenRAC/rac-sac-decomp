/* Transpose__4AMtxRC4AMtx -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the transpose of the upper 3x3 block of a source matrix into this
 * matrix, copies the bottom row of the source, and returns this matrix.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Transpose__6AMtx44RC6AMtx44.c
 * (AMtx layout; the fourth column is left untouched).
 */

typedef struct {
    float m[4][4];
} AMtx;

AMtx *Transpose__4AMtxRC4AMtx(AMtx *self, const AMtx *src)
{
    self->m[0][0] = src->m[0][0];
    self->m[1][0] = src->m[0][1];
    self->m[2][0] = src->m[0][2];
    self->m[0][1] = src->m[1][0];
    self->m[1][1] = src->m[1][1];
    self->m[2][1] = src->m[1][2];
    self->m[0][2] = src->m[2][0];
    self->m[1][2] = src->m[2][1];
    self->m[2][2] = src->m[2][2];
    self->m[3][0] = src->m[3][0];
    self->m[3][1] = src->m[3][1];
    self->m[3][2] = src->m[3][2];
    return self;
}

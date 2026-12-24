/* Transpose__4AMtx -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transposes the rotation part of a matrix in place and returns the matrix.
 */

typedef struct {
    float m[4][4];
} AMtx;

AMtx *Transpose__4AMtx(AMtx *self)
{
    float m01 = self->m[0][1];
    float m02 = self->m[0][2];
    float m10 = self->m[1][0];
    float m12 = self->m[1][2];
    float m20 = self->m[2][0];
    float m21 = self->m[2][1];

    self->m[1][0] = m01;
    self->m[2][0] = m02;
    self->m[0][1] = m10;
    self->m[2][1] = m12;
    self->m[0][2] = m20;
    self->m[1][2] = m21;
    return self;
}

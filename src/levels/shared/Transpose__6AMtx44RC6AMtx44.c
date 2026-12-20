/* Transpose__6AMtx44RC6AMtx44 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the transpose of a 4x4 float matrix into this matrix and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AddProjMatrix__14AglPrimCmndBufRC6AMtx44.c
 * (AMtx44 layout).
 */

typedef struct {
    float m[4][4];
} AMtx44;

AMtx44 *Transpose__6AMtx44RC6AMtx44(AMtx44 *self, const AMtx44 *src)
{
    self->m[0][0] = src->m[0][0];
    self->m[0][1] = src->m[1][0];
    self->m[0][2] = src->m[2][0];
    self->m[0][3] = src->m[3][0];
    self->m[1][0] = src->m[0][1];
    self->m[1][1] = src->m[1][1];
    self->m[1][2] = src->m[2][1];
    self->m[1][3] = src->m[3][1];
    self->m[2][0] = src->m[0][2];
    self->m[2][1] = src->m[1][2];
    self->m[2][2] = src->m[2][2];
    self->m[2][3] = src->m[3][2];
    self->m[3][0] = src->m[0][3];
    self->m[3][1] = src->m[1][3];
    self->m[3][2] = src->m[2][3];
    self->m[3][3] = src->m[3][3];
    return self;
}

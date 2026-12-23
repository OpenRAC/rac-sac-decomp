/* Determinant__C6AMtx44 -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the determinant of the four by four matrix, written out in full.
 */

typedef struct AMtx44 {
    float m[4][4];                  /* 0x00 */
} AMtx44;

float Determinant__C6AMtx44(const AMtx44 *self)
{
    return self->m[0][3] * self->m[1][2] * self->m[2][1] * self->m[3][0]
         - self->m[0][2] * self->m[1][3] * self->m[2][1] * self->m[3][0]
         - self->m[0][3] * self->m[1][1] * self->m[2][2] * self->m[3][0]
         + self->m[0][1] * self->m[1][3] * self->m[2][2] * self->m[3][0]
         + self->m[0][2] * self->m[1][1] * self->m[2][3] * self->m[3][0]
         - self->m[0][1] * self->m[1][2] * self->m[2][3] * self->m[3][0]
         - self->m[0][3] * self->m[1][2] * self->m[2][0] * self->m[3][1]
         + self->m[0][2] * self->m[1][3] * self->m[2][0] * self->m[3][1]
         + self->m[0][3] * self->m[1][0] * self->m[2][2] * self->m[3][1]
         - self->m[0][0] * self->m[1][3] * self->m[2][2] * self->m[3][1]
         - self->m[0][2] * self->m[1][0] * self->m[2][3] * self->m[3][1]
         + self->m[0][0] * self->m[1][2] * self->m[2][3] * self->m[3][1]
         + self->m[0][3] * self->m[1][1] * self->m[2][0] * self->m[3][2]
         - self->m[0][1] * self->m[1][3] * self->m[2][0] * self->m[3][2]
         - self->m[0][3] * self->m[1][0] * self->m[2][1] * self->m[3][2]
         + self->m[0][0] * self->m[1][3] * self->m[2][1] * self->m[3][2]
         + self->m[0][1] * self->m[1][0] * self->m[2][3] * self->m[3][2]
         - self->m[0][0] * self->m[1][1] * self->m[2][3] * self->m[3][2]
         - self->m[0][2] * self->m[1][1] * self->m[2][0] * self->m[3][3]
         + self->m[0][1] * self->m[1][2] * self->m[2][0] * self->m[3][3]
         + self->m[0][2] * self->m[1][0] * self->m[2][1] * self->m[3][3]
         - self->m[0][0] * self->m[1][2] * self->m[2][1] * self->m[3][3]
         - self->m[0][1] * self->m[1][0] * self->m[2][2] * self->m[3][3]
         + self->m[0][0] * self->m[1][1] * self->m[2][2] * self->m[3][3];
}

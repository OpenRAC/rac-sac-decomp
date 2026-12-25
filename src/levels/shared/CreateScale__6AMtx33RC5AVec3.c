/* CreateScale__6AMtx33RC5AVec3 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the matrix to the identity, writes the scale factors of the given vector
 * onto the diagonal and returns the matrix.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CreateScale__4AMtxRC5AVec3.c.
 */

typedef struct AVec3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx33 {
    AVec3 row[3];               /* 0x00 */
} AMtx33;

extern AVec3 _10AVec3Const$UNIT_X;
extern AVec3 _10AVec3Const$UNIT_Y;
extern AVec3 _10AVec3Const$UNIT_Z;

AMtx33 *CreateScale__6AMtx33RC5AVec3(AMtx33 *self, const AVec3 *scale)
{
    self->row[0] = _10AVec3Const$UNIT_X;
    self->row[1] = _10AVec3Const$UNIT_Y;
    self->row[2] = _10AVec3Const$UNIT_Z;
    self->row[0].x = scale->x;
    self->row[1].y = scale->y;
    self->row[2].z = scale->z;
    return self;
}

/* CreateScale__4AMtxRC5AVec3 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the matrix with the four basis rows of the identity and writes the
 * scale factors of the given vector onto the diagonal; returns the matrix.
 */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

typedef struct AMtx {
    float m[4][4];
} AMtx;

extern u128 _10AVec3Const$UNIT_X;
extern u128 _10AVec3Const$UNIT_Y;
extern u128 _10AVec3Const$UNIT_Z;
extern u128 _10AVec3Const$ZERO;

AMtx *CreateScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *s)
{
    *(u128 *)&self->m[0][0] = _10AVec3Const$UNIT_X;
    *(u128 *)&self->m[1][0] = _10AVec3Const$UNIT_Y;
    *(u128 *)&self->m[2][0] = _10AVec3Const$UNIT_Z;
    *(u128 *)&self->m[3][0] = _10AVec3Const$ZERO;
    self->m[0][0] = s->x;
    self->m[1][1] = s->y;
    self->m[2][2] = s->z;
    return self;
}

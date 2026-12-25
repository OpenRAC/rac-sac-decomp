/* CreateTrans__4AMtxRC5AVec3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the three basis rows of the matrix, copies the given vector to the
 * translation row and returns the matrix. The w components of the basis rows are
 * left alone; the copy takes all 16 bytes of the vector, its unnamed last word
 * included.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x;
        float y;
        float z;
    } v;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

static __inline__ void Set(AVec3 *out, float x, float y, float z)
{
    out->v.z = z;
    out->v.y = y;
    out->v.x = x;
}

AMtx *CreateTrans__4AMtxRC5AVec3(AMtx *self, const AVec3 *pos)
{
    Set(&self->row[0], 0.0f, 0.0f, 0.0f);
    Set(&self->row[1], 0.0f, 0.0f, 0.0f);
    Set(&self->row[2], 0.0f, 0.0f, 0.0f);
    self->row[3].q = pos->q;
    return self;
}

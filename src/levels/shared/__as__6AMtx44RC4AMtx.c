/* __as__6AMtx44RC4AMtx -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Widens an affine matrix to four by four: copies the three axes and the position
 * and fills the last column with 0, 0, 0, 1.
 */

typedef struct AMtxRow {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AMtxRow;

typedef struct AMtx {
    AMtxRow row[4];                 /* 0x00 */
} AMtx;

typedef struct AMtx44 {
    AMtxRow row[4];                 /* 0x00 */
} AMtx44;

static __inline__ void SetRow(AMtxRow *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void WidenRow(AMtxRow *out, const AMtxRow *in, float w)
{
    SetRow(out, in->x, in->y, in->z, w);
}

AMtx44 *__as__6AMtx44RC4AMtx(AMtx44 *self, const AMtx *from)
{
    WidenRow(&self->row[0], &from->row[0], 0.0f);
    WidenRow(&self->row[1], &from->row[1], 0.0f);
    WidenRow(&self->row[2], &from->row[2], 0.0f);
    WidenRow(&self->row[3], &from->row[3], 1.0f);
    return self;
}

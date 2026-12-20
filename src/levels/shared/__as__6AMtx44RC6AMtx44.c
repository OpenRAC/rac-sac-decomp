/* __as__6AMtx44RC6AMtx44 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Assignment operator for a 4x4 float matrix: copies all sixteen floats
 * from the source matrix and returns this matrix.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} AVec4;

typedef struct {
    AVec4 row[4];
} AMtx44;

/* AVec4::operator=, inlined for each row. */
static inline AVec4 *AVec4_assign(AVec4 *self, const AVec4 *src)
{
    self->x = src->x;
    self->y = src->y;
    self->z = src->z;
    self->w = src->w;
    return self;
}

AMtx44 *__as__6AMtx44RC6AMtx44(AMtx44 *self, const AMtx44 *src)
{
    AVec4_assign(&self->row[0], &src->row[0]);
    AVec4_assign(&self->row[1], &src->row[1]);
    AVec4_assign(&self->row[2], &src->row[2]);
    AVec4_assign(&self->row[3], &src->row[3]);
    return self;
}

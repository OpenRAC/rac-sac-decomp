/* Mul__5AVec4f -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the four components by a number and returns the vector.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

AVec4 *Mul__5AVec4f(AVec4 *self, float scale)
{
    self->x *= scale;
    self->y *= scale;
    self->z *= scale;
    self->w *= scale;
    return self;
}

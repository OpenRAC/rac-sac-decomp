/* Mul__5AVec4RC6AMtx44 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a copy of the vector by the matrix and returns the vector.
 */

struct AVec4 {
    float x;
    float y;
    float z;
    float w;
};

struct AMtx44;

extern struct AVec4 *Mul__5AVec4RC5AVec4RC6AMtx44(struct AVec4 *self, const struct AVec4 *v, const struct AMtx44 *m);

struct AVec4 *Mul__5AVec4RC6AMtx44(struct AVec4 *self, const struct AMtx44 *m)
{
    struct AVec4 tmp;

    tmp.x = self->x;
    tmp.y = self->y;
    tmp.z = self->z;
    tmp.w = self->w;
    return Mul__5AVec4RC5AVec4RC6AMtx44(self, &tmp, m);
}

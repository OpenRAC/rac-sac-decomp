/* Mul__5AVec4RC5AVec3RC6AMtx44 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Widens the vector to four components, multiplies it by the matrix into self and
 * returns self.
 */

typedef struct AVec4 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
    float w;                                /* 0xC */
} AVec4;

struct AVec3;
struct AMtx44;

extern AVec4 *__as__5AVec4RC5AVec3(AVec4 *self, const struct AVec3 *v);
extern AVec4 *Mul__5AVec4RC5AVec4RC6AMtx44(AVec4 *self, const AVec4 *v, const struct AMtx44 *m);

AVec4 *Mul__5AVec4RC5AVec3RC6AMtx44(AVec4 *self, const struct AVec3 *v, const struct AMtx44 *m)
{
    AVec4 tmp;

    __as__5AVec4RC5AVec3(&tmp, v);
    Mul__5AVec4RC5AVec4RC6AMtx44(self, &tmp, m);
    return self;
}

/* __as__5AVec4RC5AVec3 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Assigns a point: the three coordinates are copied and w becomes one.
 */

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

static __inline__ void Set(AVec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

AVec4 *__as__5AVec4RC5AVec3(AVec4 *self, const AVec3 *v)
{
    Set(self, v->x, v->y, v->z, 1.0f);
    return self;
}

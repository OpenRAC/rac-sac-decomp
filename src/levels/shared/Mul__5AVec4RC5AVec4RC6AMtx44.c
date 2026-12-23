/* Mul__5AVec4RC5AVec4RC6AMtx44 -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the vector by the matrix, adding up its rows weighted by the
 * components, and returns self.
 */

typedef struct AVec4 {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
    float w;                                /* 0xC */
} AVec4;

typedef struct AMtx44 {
    AVec4 row[4];                           /* 0x00 */
} AMtx44;

static __inline__ void SetScaled(AVec4 *self, const AVec4 *v, float s)
{
    self->x = v->x * s;
    self->y = v->y * s;
    self->z = v->z * s;
    self->w = v->w * s;
}

static __inline__ void AddScaled(AVec4 *self, const AVec4 *v, float s)
{
    self->x += v->x * s;
    self->y += v->y * s;
    self->z += v->z * s;
    self->w += v->w * s;
}

AVec4 *Mul__5AVec4RC5AVec4RC6AMtx44(AVec4 *self, const AVec4 *v, const AMtx44 *m)
{
    SetScaled(self, &m->row[0], v->x);
    AddScaled(self, &m->row[1], v->y);
    AddScaled(self, &m->row[2], v->z);
    AddScaled(self, &m->row[3], v->w);
    return self;
}

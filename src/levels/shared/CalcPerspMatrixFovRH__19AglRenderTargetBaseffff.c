/* CalcPerspMatrixFovRH__19AglRenderTargetBaseffff -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a right-handed perspective projection matrix from the vertical field
 * of view, the aspect ratio and the near and far distances.
 */

typedef struct AVec4 {
    float x;
    float y;
    float z;
    float w;
} AVec4;

typedef struct AMtx44 {
    AVec4 row[4];
} AMtx44;

static __inline__ AVec4 *Row(AMtx44 *self, int i)
{
    return &self->row[i];
}
extern float tanf(float angle);
extern AMtx44 *__as__6AMtx44RC6AMtx44(AMtx44 *self, const AMtx44 *src);

static __inline__ void Set(AVec4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void Assign(AVec4 *self, const AVec4 *src)
{
    self->x = src->x;
    self->y = src->y;
    self->z = src->z;
    self->w = src->w;
}

AMtx44 *CalcPerspMatrixFovRH__19AglRenderTargetBaseffff(AMtx44 *out, float fov, float aspect, float nearZ,
                                                       float farZ)
{
    AMtx44 m;
    AVec4 v;
    float scale = 1.0f / tanf(fov * 0.5f);

    Set(&v, scale / aspect, 0.0f, 0.0f, 0.0f);
    Assign(Row(&m, 0), &v);
    Set(&v, 0.0f, scale, 0.0f, 0.0f);
    Assign(Row(&m, 1), &v);
    Set(&v, 0.0f, 0.0f, farZ / (nearZ - farZ), -1.0f);
    Assign(Row(&m, 2), &v);
    Set(&v, 0.0f, 0.0f, nearZ * farZ / (nearZ - farZ), 0.0f);
    Assign(Row(&m, 3), &v);
    __as__6AMtx44RC6AMtx44(out, &m);
    return out;
}

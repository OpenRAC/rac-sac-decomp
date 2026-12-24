/* CalcOrthoMatrixRH__19AglRenderTargetBaseffffff -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a right-handed orthographic projection matrix from the six planes
 * of the view volume.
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

AMtx44 *CalcOrthoMatrixRH__19AglRenderTargetBaseffffff(AMtx44 *out, float left, float right, float bottom,
                                                      float top, float nearZ, float farZ)
{
    AMtx44 m;
    AVec4 v;

    Set(&v, 2.0f / (right - left), 0.0f, 0.0f, 0.0f);
    Assign(Row(&m, 0), &v);
    Set(&v, 0.0f, 2.0f / (top - bottom), 0.0f, 0.0f);
    Assign(Row(&m, 1), &v);
    Set(&v, 0.0f, 0.0f, 1.0f / (nearZ - farZ), 0.0f);
    Assign(Row(&m, 2), &v);
    Set(&v, (left + right) / (left - right), (top + bottom) / (bottom - top), nearZ / (nearZ - farZ), 1.0f);
    Assign(Row(&m, 3), &v);
    __as__6AMtx44RC6AMtx44(out, &m);
    return out;
}

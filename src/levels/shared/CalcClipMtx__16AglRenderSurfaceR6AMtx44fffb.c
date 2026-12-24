/* CalcClipMtx__16AglRenderSurfaceR6AMtx44fffb -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the clip matrix of a render surface from the near and far distances
 * and the scale, or the one that only keeps w = z when flat is set.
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

static __inline__ void Set(AVec4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

void CalcClipMtx__16AglRenderSurfaceR6AMtx44fffb(AMtx44 *out, float nearZ, float farZ, float scale,
                                                int flat)
{
    if (flat) {
        float zero = 0.0f;
        Set(&out->row[0], zero, zero, zero, zero);
        Set(&out->row[1], zero, zero, zero, zero);
        Set(&out->row[2], zero, zero, zero, 1.0f);
        Set(&out->row[3], zero, zero, zero, zero);
    } else {
        float n = -nearZ;
        float f = -farZ;
        float s = scale * (2.0f / 2047.0f);

        Set(&out->row[0], s, 0.0f, 0.0f, 0.0f);
        Set(&out->row[1], 0.0f, s, 0.0f, 0.0f);
        Set(&out->row[2], 0.0f, 0.0f, (f + n) / (f - n), 1.0f);
        Set(&out->row[3], 0.0f, 0.0f, f * n * -2.0f / (f - n), 0.0f);
    }
}

/* CalcClipMtx__10McpLoadingPA3_ffffb -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the clip matrix of the loading screen from the near and far distances
 * and a scale; the flag asks for a matrix that only copies z into w.
 */

typedef struct McpLoading McpLoading;

static __inline__ void SetRow(float *row, float x, float y, float z, float w)
{
    row[0] = x;
    row[1] = y;
    row[2] = z;
    row[3] = w;
}

void CalcClipMtx__10McpLoadingPA3_ffffb(McpLoading *self, float (*m)[4], float nearZ, float farZ, float size, int flat)
{
    if (flat) {
        float scale = 0.0f;

        SetRow(m[0], scale, 0.0f, 0.0f, 0.0f);
        SetRow(m[1], 0.0f, scale, 0.0f, 0.0f);
        SetRow(m[2], 0.0f, 0.0f, 0.0f, 1.0f);
        SetRow(m[3], 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        float n = -nearZ;
        float f = -farZ;
        float scale = size * (2.0f / 2047.0f);

        SetRow(m[0], scale, 0.0f, 0.0f, 0.0f);
        SetRow(m[1], 0.0f, scale, 0.0f, 0.0f);
        SetRow(m[2], 0.0f, 0.0f, (f + n) / (f - n), 1.0f);
        SetRow(m[3], 0.0f, 0.0f, f * n * -2.0f / (f - n), 0.0f);
    }
}

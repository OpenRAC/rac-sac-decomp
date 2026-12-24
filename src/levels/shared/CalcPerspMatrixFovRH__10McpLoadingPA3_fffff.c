/* CalcPerspMatrixFovRH__10McpLoadingPA3_fffff -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a right-handed perspective matrix from a field of view, an aspect
 * ratio and the near and far distances.
 */

typedef struct McpLoading McpLoading;

extern float tanf(float angle);

static __inline__ void SetRow(float *row, float x, float y, float z, float w)
{
    row[0] = x;
    row[1] = y;
    row[2] = z;
    row[3] = w;
}

void CalcPerspMatrixFovRH__10McpLoadingPA3_fffff(McpLoading *self, float (*m)[4], float fov, float aspect, float nearZ, float farZ)
{
    float yScale = 1.0f / tanf(fov * 0.5f);
    float xScale = yScale / aspect;

    SetRow(m[0], xScale, 0.0f, 0.0f, 0.0f);
    SetRow(m[1], 0.0f, yScale, 0.0f, 0.0f);
    SetRow(m[2], 0.0f, 0.0f, farZ / (nearZ - farZ), -1.0f);
    SetRow(m[3], 0.0f, 0.0f, nearZ * farZ / (nearZ - farZ), 0.0f);
}

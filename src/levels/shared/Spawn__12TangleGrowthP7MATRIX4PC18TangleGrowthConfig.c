/* Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a tangle growth at the given matrix with its configuration.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct TangleGrowthConfig {
    int unk_00;                     /* 0x00 */
} TangleGrowthConfig;

typedef struct TangleGrowth {
    char pad_00[0xC];
    const TangleGrowthConfig *config;   /* 0x0C */
    MATRIX4 matrix;                 /* 0x10 */
    float unk_50;                   /* 0x50 */
    float unk_54;                   /* 0x54 */
    int unk_58;                     /* 0x58 */
} TangleGrowth;

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

void Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig(TangleGrowth *self, MATRIX4 *matrix, const TangleGrowthConfig *config)
{
    self->config = config;
    self->unk_58 = config->unk_00;
    CopyMatrix(&self->matrix, matrix);
    self->unk_50 = 75.0f;
    self->unk_54 = 25.0f;
}

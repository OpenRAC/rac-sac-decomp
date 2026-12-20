/* Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig -- 172 bytes. LEVEL1.REL 0x12B798 (13 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA0; 2 of 43 words differ.
 * The matrix copy and everything before it match. The final two float
 * stores are emitted in the opposite order from retail: retail stores the
 * second field first and puts the first-field store in the return delay
 * slot. This is store scheduling.
 *
 * Initialises a tangle growth actor: stores the config pointer, copies the
 * config's first word, copies a 4x4 matrix into the actor, and sets two
 * timing floats.
 *
 * Reopen with the matrix copy kept element by element in its current order
 * and the two floats assigned as plain literals after it, which may let the
 * scheduler place the stores as retail does.
 */
typedef struct M4 {
    float f[16];
} M4;

typedef struct TangleGrowthConfig {
    int w_00;                   /* 0x00 */
} TangleGrowthConfig;

typedef struct TangleGrowth {
    unsigned char pad_00[0x0C];
    const TangleGrowthConfig *cfg_0C;   /* 0x0C */
    M4 mtx_10;                  /* 0x10 */
    float f_50;                 /* 0x50 */
    float f_54;                 /* 0x54 */
    int w_58;                   /* 0x58 */
} TangleGrowth;

void Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig(TangleGrowth *self, const M4 *mtx, const TangleGrowthConfig *cfg)
{
    M4 *dst;
    float hi = 75.0f;
    float lo = 25.0f;

    self->cfg_0C = cfg;
    dst = &self->mtx_10;
    self->w_58 = cfg->w_00;
    dst->f[8] = mtx->f[8];
    dst->f[9] = mtx->f[9];
    dst->f[10] = mtx->f[10];
    dst->f[11] = mtx->f[11];
    dst->f[0] = mtx->f[0];
    dst->f[1] = mtx->f[1];
    dst->f[2] = mtx->f[2];
    dst->f[3] = mtx->f[3];
    dst->f[4] = mtx->f[4];
    dst->f[5] = mtx->f[5];
    dst->f[6] = mtx->f[6];
    dst->f[7] = mtx->f[7];
    dst->f[12] = mtx->f[12];
    dst->f[13] = mtx->f[13];
    dst->f[14] = mtx->f[14];
    dst->f[15] = mtx->f[15];
    self->f_54 = lo;
    self->f_50 = hi;
}

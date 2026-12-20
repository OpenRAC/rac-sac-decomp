/* Update__9AlertIdlef -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the alert detection update for the idle alert state, passing the
 * alert configuration, data and the owner's moby and matrix to the detector.
 */

typedef struct AlertUpdOwner {
    char pad_00[0x4];
    struct AlertUpdCtx *ctx;       /* 0x04 */
    char pad_08[0x8];
    struct AlertUpdCfg *cfg;       /* 0x10 */
    unsigned int level;            /* 0x14 */
} AlertUpdOwner;

typedef struct AlertUpdCtx {
    char pad_00[0x10];
    void *matrix;                  /* 0x10 */
} AlertUpdCtx;

typedef struct AlertUpdCfg {
    void *data;                    /* 0x00 */
    void *config;                  /* 0x04 */
    void *moby;                    /* 0x08 */
} AlertUpdCfg;

extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
    void *moby, void *moby2, const void *config, void *data, const void *matrix, unsigned int level);

void Update__9AlertIdlef(AlertUpdOwner *self, float dt)
{
    AlertUpdCtx *ctx = self->ctx;
    AlertUpdCfg *cfg = self->cfg;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        cfg->moby, ctx->matrix, cfg->config, cfg->data, ctx->matrix, self->level);
}

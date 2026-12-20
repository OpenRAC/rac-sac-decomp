/* Update__19AlertControllerWaitf -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the alert controller's wait state: forwards the
 * detection update for the alert with its owning moby and config.
 */

typedef struct AlertWaitData {
    void *dataPtr;             /* 0x00 */
    void *configPtr;           /* 0x04 */
    void *mobyPtr;             /* 0x08 */
} AlertWaitData;

typedef struct AlertWaitCtx {
    char pad_00[0x10];
    void *matrixPtr;           /* 0x10 */
} AlertWaitCtx;

typedef struct AlertWaitOwner {
    char pad_00[0x4];
    AlertWaitCtx *ctx;         /* 0x04 */
    char pad_08[0x10];
    AlertWaitData *data;       /* 0x18 */
    unsigned int state;        /* 0x1C */
} AlertWaitOwner;

extern void Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(void *moby, void *moby2, void *config, void *data, void *matrix, unsigned int state);

void Update__19AlertControllerWaitf(AlertWaitOwner *self)
{
    AlertWaitCtx *ctx = self->ctx;
    AlertWaitData *data = self->data;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(data->mobyPtr, ctx->matrixPtr, data->configPtr, data->dataPtr, ctx->matrixPtr, self->state);
}

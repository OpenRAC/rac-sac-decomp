/* CalcBillboardMtx__C19AglRenderTargetBaseR4AMtxRC4AMtx -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a matrix to face the camera of the render target: multiplies it by
 * the inverse camera rotation and keeps its position.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct AglRenderTargetBase {
    char pad_00[0x100];
    AMtx worldToCamera;                 /* 0x100 */
} AglRenderTargetBase;

extern const u128 _10AVec3Const$ZERO;
extern void *Transpose__4AMtx(AMtx *self);
extern void *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);

AMtx *CalcBillboardMtx__C19AglRenderTargetBaseR4AMtxRC4AMtx(const AglRenderTargetBase *self, AMtx *out,
                                                          const AMtx *in)
{
    AMtx rotation = self->worldToCamera;

    Transpose__4AMtx(&rotation);
    rotation.row[3] = _10AVec3Const$ZERO;
    Mul__4AMtxRC4AMtxT1(out, in, &rotation);
    out->row[3] = in->row[3];
    return out;
}

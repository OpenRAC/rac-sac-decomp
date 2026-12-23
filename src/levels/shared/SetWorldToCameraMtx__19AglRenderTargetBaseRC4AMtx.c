/* SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the world-to-camera matrix and its inverse, and marks the render
 * target as changed.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 r0;                    /* 0x00 */
    u128 r1;                    /* 0x10 */
    u128 r2;                    /* 0x20 */
    u128 r3;                    /* 0x30 */
} AMtx;

typedef struct AglRenderTargetBase {
    char pad_00[0x30];
    unsigned long long flags;   /* 0x30 */
    char pad_38[0xC8];
    AMtx worldToCamera;         /* 0x100 */
    AMtx cameraToWorld;         /* 0x140 */
} AglRenderTargetBase;

extern AMtx *Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);

static __inline__ void CopyMtx(AMtx *out, const AMtx *in)
{
    u128 r0 = in->r0;
    u128 r1 = in->r1;
    u128 r2 = in->r2;
    u128 r3 = in->r3;

    out->r0 = r0;
    out->r1 = r1;
    out->r2 = r2;
    out->r3 = r3;
}

void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(AglRenderTargetBase *self, const AMtx *mtx)
{
    CopyMtx(&self->worldToCamera, mtx);
    Inv__4AMtxRC4AMtx(&self->cameraToWorld, mtx);
    self->flags |= 0x10000;
}

/* SetParamsToRenderTarget__17ApeCameraInstanceP15AglRenderTarget -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the camera up to date and gives its view matrix, the inverse of its
 * world matrix, and its field of view to a render target.
 * The matrix pointer that the inversion returns is not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeCameraInstance {
    char pad_00[0x50];
    AMtx world;                             /* 0x50 */
    char pad_90[0xC0];
    float fov;                              /* 0x150 */
} ApeCameraInstance;

struct AglRenderTarget;

extern void Sync__6ApeObjbT1(ApeCameraInstance *self, int a, int b);
extern AMtx *Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);
extern void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(struct AglRenderTarget *target, const AMtx *mtx);
extern void SetFOV__19AglRenderTargetBasef(struct AglRenderTarget *target, float fov);

/* The inverse of a matrix. */
static __inline__ void Invert(AMtx *out, const AMtx *in)
{
    Inv__4AMtxRC4AMtx(out, in);
}

void SetParamsToRenderTarget__17ApeCameraInstanceP15AglRenderTarget(ApeCameraInstance *self, struct AglRenderTarget *target)
{
    AMtx world;
    AMtx view;
    float fov;

    Sync__6ApeObjbT1(self, 0, 0);
    world = self->world;
    fov = self->fov;
    Invert(&view, &world);
    SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(target, &view);
    SetFOV__19AglRenderTargetBasef(target, fov);
}

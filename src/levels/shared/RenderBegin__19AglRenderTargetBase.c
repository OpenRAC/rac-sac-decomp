/* RenderBegin__19AglRenderTargetBase -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the render target current: refreshes its matrices, copies them to the
 * shared render state and starts new render lists.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AMtx44 {
    AVec4 row[4];
} AMtx44;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct AglRenderTargetBase {
    char pad_000[0x0C];
    const VMethod *vtbl;            /* 0x00C */
    char pad_010[0xF0];
    AMtx worldToCamera;             /* 0x100 */
    char pad_140[0x40];
    AMtx44 renderMtx;               /* 0x180 */
} AglRenderTargetBase;

/* The matrices of the current render target. */
typedef struct AglRenderMatrices {
    AMtx44 renderMtx;               /* 0x00 */
    AMtx worldToCamera;             /* 0x40 */
    AMtx cameraToWorld;             /* 0x80 */
} AglRenderMatrices;

extern AglRenderMatrices D_FE_00225700;
extern int _12AglRenderMgr$s_renderTimestamp;
extern AglRenderTargetBase *_12AglRenderMgr$s_pRenderTarget;

extern void CalcRenderMatrices__19AglRenderTargetBase(AglRenderTargetBase *self);
extern AMtx *Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);
extern void ResetLists__12AglRenderMgr(void);
extern void BeginRenderTarget__10AglPrimMgr(void);

static __inline__ AVec4 *AssignVec4(AVec4 *self, const AVec4 *in)
{
    self->x = in->x;
    self->y = in->y;
    self->z = in->z;
    self->w = in->w;
    return self;
}

static __inline__ AMtx44 *AssignMtx44(AMtx44 *self, const AMtx44 *in)
{
    AssignVec4(&self->row[0], &in->row[0]);
    AssignVec4(&self->row[1], &in->row[1]);
    AssignVec4(&self->row[2], &in->row[2]);
    AssignVec4(&self->row[3], &in->row[3]);
    return self;
}

static __inline__ AMtx *AssignMtx(AMtx *self, const AMtx *in)
{
    u128 row0 = in->row[0];
    u128 row1 = in->row[1];
    u128 row2 = in->row[2];
    u128 row3 = in->row[3];

    self->row[0] = row0;
    self->row[1] = row1;
    self->row[2] = row2;
    self->row[3] = row3;
    return self;
}

void RenderBegin__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    self->vtbl[3].func((char *)self + self->vtbl[3].delta);
    _12AglRenderMgr$s_pRenderTarget = self;
    _12AglRenderMgr$s_renderTimestamp++;
    CalcRenderMatrices__19AglRenderTargetBase(self);
    AssignMtx44(&D_FE_00225700.renderMtx, &self->renderMtx);
    AssignMtx(&D_FE_00225700.worldToCamera, &self->worldToCamera);
    Inv__4AMtxRC4AMtx(&D_FE_00225700.cameraToWorld, &self->worldToCamera);
    self->vtbl[4].func((char *)self + self->vtbl[4].delta);
    ResetLists__12AglRenderMgr();
    BeginRenderTarget__10AglPrimMgr();
}

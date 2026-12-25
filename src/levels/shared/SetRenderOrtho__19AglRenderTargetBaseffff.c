/* SetRenderOrtho__19AglRenderTargetBaseffff -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds an orthographic projection for the given rectangle, derives the
 * world to projection matrix and the clip planes from it, and publishes
 * the matrices for the renderer.
 * The pointers returned by the matrix product and the inversion are not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec4;

typedef struct AMtx44 {
    AVec4 row[4];               /* 0x00 */
} AMtx44;

typedef struct AMtx {
    u128 row[4];                /* 0x00 */
} AMtx;

typedef struct AglRenderMatrices {
    AMtx44 worldToProj;         /* 0x00 */
    AMtx worldToCamera;         /* 0x40 */
    AMtx cameraToWorld;         /* 0x80 */
} AglRenderMatrices;

typedef struct AglRenderTargetBase {
    char pad_00[0x38];
    float nearZ;                /* 0x38 */
    float farZ;                 /* 0x3C */
    char pad_40[0x40];
    char frustum[0x80];         /* 0x80 */
    AMtx worldToCamera;         /* 0x100 */
    AMtx cameraToWorld;         /* 0x140 */
    AMtx44 worldToProj;         /* 0x180 */
    AMtx44 proj;                /* 0x1C0 */
} AglRenderTargetBase;

extern AglRenderMatrices D_FE_00225700;

extern AMtx44 CalcOrthoMatrixRH__19AglRenderTargetBaseffffff(float left, float right, float bottom, float top, float nearZ, float farZ);
extern AMtx44 *Mul__6AMtx44RC4AMtxRC6AMtx44(AMtx44 *self, const AMtx *a, const AMtx44 *b);
extern void CalcClipPlanes__10AglFrustumRC6AMtx44(void *self, const AMtx44 *m);
extern AMtx *Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);

static __inline__ void CopyVec4(AVec4 *out, const AVec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyMtx44(AMtx44 *out, const AMtx44 *in)
{
    CopyVec4(&out->row[0], &in->row[0]);
    CopyVec4(&out->row[1], &in->row[1]);
    CopyVec4(&out->row[2], &in->row[2]);
    CopyVec4(&out->row[3], &in->row[3]);
}

static __inline__ void CopyMtx(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0];
    u128 r1 = in->row[1];
    u128 r2 = in->row[2];
    u128 r3 = in->row[3];

    out->row[0] = r0;
    out->row[1] = r1;
    out->row[2] = r2;
    out->row[3] = r3;
}

void SetRenderOrtho__19AglRenderTargetBaseffff(AglRenderTargetBase *self, float left, float right, float bottom, float top)
{
    AMtx44 proj;

    proj = CalcOrthoMatrixRH__19AglRenderTargetBaseffffff(left, right, bottom, top, self->nearZ, self->farZ);
    CopyMtx44(&self->proj, &proj);
    Mul__6AMtx44RC4AMtxRC6AMtx44(&self->worldToProj, &self->worldToCamera, &self->proj);
    CalcClipPlanes__10AglFrustumRC6AMtx44(self->frustum, &self->worldToProj);
    CopyMtx44(&D_FE_00225700.worldToProj, &self->worldToProj);
    CopyMtx(&D_FE_00225700.worldToCamera, &self->worldToCamera);
    Inv__4AMtxRC4AMtx(&D_FE_00225700.cameraToWorld, &self->worldToCamera);
}

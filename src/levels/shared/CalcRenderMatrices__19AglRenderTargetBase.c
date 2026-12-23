/* CalcRenderMatrices__19AglRenderTargetBase -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the projection matrix, the render matrix and the clip planes when
 * the render target is marked dirty.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AMtx44 {
    AVec4 row[4];
} AMtx44;

typedef struct AglRenderSurfaceBase {
    char pad_00[0x28];
    int width;                      /* 0x28 */
    int height;                     /* 0x2C */
} AglRenderSurfaceBase;

typedef struct AglRenderTargetBase {
    char pad_000[0x30];
    union {
        unsigned long long all;
        struct {
            unsigned char type;             /* 0x030 */
            unsigned char projectionType;   /* 0x031 */
            unsigned char state;            /* 0x032 */
            float fov;              /* 0x034 */
        } part;
    } flags;                        /* 0x030 */
    float nearZ;                    /* 0x038 */
    float farZ;                     /* 0x03C */
    char pad_040[0x10];
    float aspectRatio;              /* 0x050 */
    char pad_054[0x2C];
    AVec4 clipPlanes[6];            /* 0x080 */
    AglRenderSurfaceBase *surface;  /* 0x0E0 */
    char pad_0E4[0x1C];
    AVec4 worldToCamera[4];         /* 0x100 */
    char pad_140[0x40];
    AMtx44 renderMtx;               /* 0x180 */
    AMtx44 projection;              /* 0x1C0 */
} AglRenderTargetBase;

extern AMtx44 CalcOrthoMatrixRH__19AglRenderTargetBaseffffff(float left, float right, float bottom, float top,
                                                             float nearZ, float farZ);
extern AMtx44 CalcPerspMatrixFovRH__19AglRenderTargetBaseffff(float fov, float aspectRatio, float nearZ, float farZ);
extern AMtx44 *Mul__6AMtx44RC4AMtxRC6AMtx44(AMtx44 *self, const void *a, const AMtx44 *b);
extern void CalcClipPlanes__10AglFrustumRC6AMtx44(AVec4 *planes, const AMtx44 *m);

/* Bit 0 of the third flag byte: the matrices are out of date. */
static __inline__ unsigned char GetStateFlags(const AglRenderTargetBase *self)
{
    return self->flags.all >> 16;
}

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

void CalcRenderMatrices__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    if (GetStateFlags(self) & 1) {
        AMtx44 projection;

        self->flags.all &= ~0x10000LL;
        if (self->flags.part.projectionType == 0) {
            projection = CalcOrthoMatrixRH__19AglRenderTargetBaseffffff(0.0f, self->surface->width,
                                                                        self->surface->height, 0.0f, self->nearZ,
                                                                        self->farZ);
            AssignMtx44(&self->projection, &projection);
        } else {
            projection = CalcPerspMatrixFovRH__19AglRenderTargetBaseffff(self->flags.part.fov, self->aspectRatio,
                                                                         self->nearZ, self->farZ);
            AssignMtx44(&self->projection, &projection);
        }
        Mul__6AMtx44RC4AMtxRC6AMtx44(&self->renderMtx, self->worldToCamera, &self->projection);
        CalcClipPlanes__10AglFrustumRC6AMtx44(self->clipPlanes, &self->renderMtx);
    }
}

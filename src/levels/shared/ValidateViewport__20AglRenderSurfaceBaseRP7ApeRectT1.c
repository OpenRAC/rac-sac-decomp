/* ValidateViewport__20AglRenderSurfaceBaseRP7ApeRectT1 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces a missing viewport by one that covers the whole surface, and a
 * missing scissor by a copy of the viewport. On first use each static rectangle is
 * zeroed and then filled at once, as the retail code does.
 */

typedef struct ApeRect {
    unsigned short left;                /* 0x00 */
    unsigned short top;                 /* 0x02 */
    unsigned short right;               /* 0x04 */
    unsigned short bottom;              /* 0x06 */
} ApeRect;

typedef struct AglRenderSurfaceBase {
    char pad_00[0x28];
    unsigned int width;                 /* 0x28 */
    unsigned int height;                /* 0x2C */
} AglRenderSurfaceBase;

/* Two function statics, each followed by its construction guard. */
extern ApeRect D_FE_00225328;
extern int D_FE_00225330;
extern ApeRect D_FE_00225338;
extern int D_FE_00225340;

static __inline__ void Set(ApeRect *self, int left, int top, int right, int bottom)
{
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static __inline__ unsigned int GetWidth(const AglRenderSurfaceBase *self)
{
    return self->width;
}

static __inline__ unsigned int GetHeight(const AglRenderSurfaceBase *self)
{
    return self->height;
}

void ValidateViewport__20AglRenderSurfaceBaseRP7ApeRectT1(AglRenderSurfaceBase *self, ApeRect **viewport,
                                                         ApeRect **scissor)
{
    if (*viewport == 0) {
        if (D_FE_00225330 == 0) {
            D_FE_00225330 = 1;
            Set(&D_FE_00225328, 0, 0, 0, 0);
        }
        D_FE_00225328.left = 0;
        D_FE_00225328.top = 0;
        D_FE_00225328.right = GetWidth(self);
        D_FE_00225328.bottom = GetHeight(self);
        *viewport = &D_FE_00225328;
    }
    if (*scissor == 0) {
        if (D_FE_00225340 == 0) {
            D_FE_00225340 = 1;
            Set(&D_FE_00225338, 0, 0, 0, 0);
        }
        D_FE_00225338.left = (*viewport)->left;
        D_FE_00225338.top = (*viewport)->top;
        D_FE_00225338.right = (*viewport)->right;
        D_FE_00225338.bottom = (*viewport)->bottom;
        *scissor = &D_FE_00225338;
    }
}

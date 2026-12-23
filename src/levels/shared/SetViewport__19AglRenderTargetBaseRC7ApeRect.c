/* SetViewport__19AglRenderTargetBaseRC7ApeRect -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the viewport clamped to the screen, resets the scissor rectangle to
 * it and records whether it covers the whole screen.
 */

typedef struct ApeRect {
    unsigned short left;            /* 0x00 */
    unsigned short top;             /* 0x02 */
    unsigned short right;           /* 0x04 */
    unsigned short bottom;          /* 0x06 */
} __attribute__((aligned(8))) ApeRect;

typedef struct AglRenderTargetBase {
    char pad_00[0x30];
    unsigned long long flags;       /* 0x30 */
    char pad_38[0x08];
    ApeRect viewport;               /* 0x40 */
    ApeRect scissor;                /* 0x48 */
} AglRenderTargetBase;

typedef struct AglGlobals {
    ApeRect screen;                 /* 0x00 */
} AglGlobals;

extern AglGlobals gaglGlobals;

extern void SetScissor__19AglRenderTargetBaseRC7ApeRect(AglRenderTargetBase *self, const ApeRect *rect);

static __inline__ void CopyRect(ApeRect *out, const ApeRect *in)
{
    out->left = in->left;
    out->top = in->top;
    out->right = in->right;
    out->bottom = in->bottom;
}

static __inline__ void SetRect(ApeRect *out, unsigned short left, unsigned short top, unsigned short right,
                               unsigned short bottom)
{
    out->left = left;
    out->top = top;
    out->right = right;
    out->bottom = bottom;
}

void SetViewport__19AglRenderTargetBaseRC7ApeRect(AglRenderTargetBase *self, const ApeRect *rect)
{
    ApeRect scissor;

    CopyRect(&self->viewport, rect);
    self->viewport.right = (self->viewport.right < gaglGlobals.screen.right) ? self->viewport.right
                                                                             : gaglGlobals.screen.right;
    self->viewport.bottom = (self->viewport.bottom < gaglGlobals.screen.bottom) ? self->viewport.bottom
                                                                                : gaglGlobals.screen.bottom;
    SetRect(&scissor, self->viewport.left, self->viewport.top, self->viewport.right, self->viewport.bottom);
    SetScissor__19AglRenderTargetBaseRC7ApeRect(self, &scissor);
    if (self->viewport.left == 0 && self->viewport.top == 0 && self->viewport.right == gaglGlobals.screen.right
        && self->viewport.bottom == gaglGlobals.screen.bottom)
        self->flags |= 0x20000;
    else
        self->flags &= ~0x20000LL;
}

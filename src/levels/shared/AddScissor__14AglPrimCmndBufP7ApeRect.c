/* AddScissor__14AglPrimCmndBufP7ApeRect -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clamps the requested scissor rectangle to the render target and records it as
 * a command when it differs from the current one.
 */

typedef struct ApeRect {
    unsigned short x;           /* 0x00 */
    unsigned short y;           /* 0x02 */
    unsigned short w;           /* 0x04 */
    unsigned short h;           /* 0x06 */
} ApeRect;

/* One edge of the clipped rectangle. */
typedef struct Bound {
    int v;
} Bound;

typedef struct AglPrimCmndBuf {
    char *base;                 /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[0x8];
    char *cur;                  /* 0x10 */
    char pad_14[0x70];
    ApeRect scissor;            /* 0x84 */
} AglPrimCmndBuf;

typedef struct AglRenderTarget {
    char pad_00[0x48];
    ApeRect viewport;           /* 0x48 */
} AglRenderTarget;

extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern int ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(const int *value, const unsigned short *low, const int *high);
extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(AglPrimCmndBuf *self, int cmnd,
                                                                      unsigned char flags, unsigned int a,
                                                                      unsigned int b);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);

static __inline__ char *Reserve(AglPrimCmndBuf *self, unsigned int size, unsigned int align)
{
    char *p = self->cur;

    if (self->end < p + size + align - 1)
        p = self->base;
    p = ApeAlign__H1ZPc_X01Ui_X01(p, align);
    self->cur = p;
    return p;
}

static __inline__ void AddData(AglPrimCmndBuf *self, const void *data, unsigned int size, unsigned int align)
{
    memcpy(Reserve(self, size, align), data, size);
    self->cur += size;
}

static __inline__ void SetRect(ApeRect *rect, unsigned short x, unsigned short y, unsigned short w, unsigned short h)
{
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsSameRect(const ApeRect *a, const ApeRect *b)
{
    Bool same;

    same.value = a->x == b->x && a->y == b->y && a->w == b->w && a->h == b->h;
    return same;
}

static __inline__ void CopyRect(ApeRect *out, const ApeRect *in)
{
    out->x = in->x;
    out->y = in->y;
    out->w = in->w;
    out->h = in->h;
}

void AddScissor__14AglPrimCmndBufP7ApeRect(AglPrimCmndBuf *self, ApeRect *rect)
{
    ApeRect scissor;
    ApeRect *view = &_12AglRenderMgr$s_pRenderTarget->viewport;
    Bound left, right, top, bottom;

    left.v = view->x;
    right.v = view->w + left.v;
    top.v = view->y;
    bottom.v = view->h + top.v;

    if (rect != 0) {
        {
            int high = rect->x + rect->w;
            left.v = ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(&left.v, &rect->x, &high);
        }
        {
            int high = rect->x + rect->w;
            right.v = ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(&right.v, &rect->x, &high);
        }
        {
            int high = rect->y + rect->h;
            top.v = ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(&top.v, &rect->y, &high);
        }
        {
            int high = rect->y + rect->h;
            bottom.v = ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(&bottom.v, &rect->y, &high);
        }
    }
    SetRect(&scissor, left.v, top.v, right.v - left.v, bottom.v - top.v);
    if (!IsSameRect(&scissor, &self->scissor).value) {
        CopyRect(&self->scissor, &scissor);
        AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 7, 0, 0, 0);
        AddData(self, &scissor, sizeof(scissor), 4);
    }
}

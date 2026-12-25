/* ResetRenderOrtho__19AglRenderTargetBase -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the orthographic projection that covers the whole surface.
 */

typedef struct AglRenderTargetBase AglRenderTargetBase;

typedef struct AglRenderSurface {
    char pad_00[0x28];
    int width;                  /* 0x28 */
    int height;                 /* 0x2C */
} AglRenderSurface;

typedef struct AglRenderTargetVtbl {
    char pad_00[0x28];
    short setRenderOrthoDelta;  /* 0x28 */
    short pad_2A;
    void (*setRenderOrtho)(void *self, float left, float right, float bottom, float top); /* 0x2C */
} AglRenderTargetVtbl;

struct AglRenderTargetBase {
    char pad_00[0xC];
    const AglRenderTargetVtbl *vtbl; /* 0x0C */
    char pad_10[0xD0];
    AglRenderSurface *surface;  /* 0xE0 */
};

void ResetRenderOrtho__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    AglRenderSurface *surface = self->surface;

    self->vtbl->setRenderOrtho((char *)self + self->vtbl->setRenderOrthoDelta,
                               0.0f, (float)surface->width, (float)surface->height, 0.0f);
}

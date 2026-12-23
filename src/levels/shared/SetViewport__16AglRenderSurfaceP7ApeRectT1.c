/* SetViewport__16AglRenderSurfaceP7ApeRectT1 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Validates the viewport, then rebuilds the projection matrices that depend
 * on it and copies them to the scratchpad.
 */

typedef struct AMtx44 {
    float m[4][4];
} AMtx44;

typedef struct AMtx AMtx;
typedef struct ApeRect ApeRect;

typedef struct AglRenderSurface {
    char pad_00[0x30];
    AMtx44 clipMtx;                         /* 0x30 */
} AglRenderSurface;

typedef struct AglRenderTarget {
    char pad_00[0x100];
    char viewMtx[0x80];                     /* 0x100 */
    AMtx44 projMtx;                         /* 0x180 */
    AMtx44 viewProjMtx;                     /* 0x1C0 */
} AglRenderTarget;

/* Matrices kept in the scratchpad for the renderer. */
#define SPR_PROJ_VIEWPORT      ((AMtx44 *)0x700000B0)
#define SPR_VIEW_CLIP          ((AMtx44 *)0x700000F0)
#define SPR_VIEWPROJ_VIEWPORT  ((AMtx44 *)0x70000130)
#define SPR_CLIP               ((AMtx44 *)0x70000170)

extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern const AMtx _9AMtxConst$IDENTITY;
extern void ValidateViewport__20AglRenderSurfaceBaseRP7ApeRectT1(AglRenderSurface *self, ApeRect **viewport,
                                                                 ApeRect **scissor);
extern int CalcViewportMtx__16AglRenderSurfaceR6AMtx44PC7ApeRectff(AMtx44 *out, const ApeRect *viewport,
                                                                    float offsetX, float offsetY);
extern void CalcClipMtx__16AglRenderSurfaceR6AMtx44(AMtx44 *out);
extern void Mul__6AMtx44RC6AMtx44T1(AMtx44 *self, const AMtx44 *a, const AMtx44 *b);
extern void Mul__6AMtx44RC4AMtxRC6AMtx44(AMtx44 *self, const AMtx *a, const AMtx44 *b);
extern void sceVu0CopyMatrix(AMtx44 *dst, AMtx44 *src);
extern void SetVU1Globals__16AglRenderSurface(AglRenderSurface *self);

void SetViewport__16AglRenderSurfaceP7ApeRectT1(AglRenderSurface *self, ApeRect *viewport, ApeRect *scissor)
{
    AMtx44 result;
    AMtx44 viewportMtx;
    AglRenderTarget *target;

    ValidateViewport__20AglRenderSurfaceBaseRP7ApeRectT1(self, &viewport, &scissor);
    target = _12AglRenderMgr$s_pRenderTarget;
    CalcViewportMtx__16AglRenderSurfaceR6AMtx44PC7ApeRectff(&viewportMtx, viewport, 0.0f, 0.0f);
    Mul__6AMtx44RC6AMtx44T1(&result, &target->projMtx, &viewportMtx);
    sceVu0CopyMatrix(SPR_PROJ_VIEWPORT, &result);
    Mul__6AMtx44RC6AMtx44T1(&result, &target->viewProjMtx, &viewportMtx);
    sceVu0CopyMatrix(SPR_VIEWPROJ_VIEWPORT, &result);
    CalcClipMtx__16AglRenderSurfaceR6AMtx44(&self->clipMtx);
    Mul__6AMtx44RC4AMtxRC6AMtx44(&result, (const AMtx *)target->viewMtx, &self->clipMtx);
    sceVu0CopyMatrix(SPR_VIEW_CLIP, &result);
    Mul__6AMtx44RC4AMtxRC6AMtx44(&result, &_9AMtxConst$IDENTITY, &self->clipMtx);
    sceVu0CopyMatrix(SPR_CLIP, &result);
    SetVU1Globals__16AglRenderSurface(self);
}

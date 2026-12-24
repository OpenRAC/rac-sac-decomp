/* Render__16AglRenderListMgr -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the cached render state and draws the render lists of the current
 * target in order; the full path adds the stencil shadows, the depth bias of
 * the translucent lists and the post processing.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0x30];
    unsigned char type;                 /* 0x30 */
} AglRenderTargetBase;

typedef struct AglIRenderList AglIRenderList;
typedef struct AglStencilShadowsBase AglStencilShadowsBase;

extern AglRenderTargetBase *_12AglRenderMgr$s_pRenderTarget;
extern long long _18AglRenderStateBase$s_cachedTest;
extern long long _18AglRenderStateBase$s_cachedBlend;
extern AglIRenderList s_opaque;
extern AglIRenderList s_panorama;
extern AglIRenderList s_preshadow;
extern AglStencilShadowsBase *s_stencilShadows;
extern AglIRenderList s_postShadow;
extern AglIRenderList s_translucent1;
extern AglIRenderList s_translucent2;
extern AglIRenderList s_effects1;
extern AglIRenderList s_ui;
extern AglIRenderList s_postPrim;

extern void Render__14AglIRenderList(AglIRenderList *list);
extern void Render__15AglRenderListUI(AglIRenderList *list);
extern void RenderQueue__21AglStencilShadowsBase(AglStencilShadowsBase *shadows);
extern void agxSetDepthBias__Fff(float bias, float slope);
extern void Render__10AglPrimMgr(void);
extern void PostProcess__19AglRenderTargetBase(AglRenderTargetBase *target);

static __inline__ void InvalidateStateCache(void)
{
    _18AglRenderStateBase$s_cachedBlend = -1;
    _18AglRenderStateBase$s_cachedTest = -1;
}

void Render__16AglRenderListMgr(void)
{
    AglRenderTargetBase *target;

    InvalidateStateCache();
    target = _12AglRenderMgr$s_pRenderTarget;
    if (target->type == 0) {
        Render__14AglIRenderList(&s_opaque);
        Render__14AglIRenderList(&s_panorama);
        Render__14AglIRenderList(&s_preshadow);
        RenderQueue__21AglStencilShadowsBase(s_stencilShadows);
        InvalidateStateCache();
        Render__14AglIRenderList(&s_postShadow);
        agxSetDepthBias__Fff(0.0f, -0.0001f);
        Render__14AglIRenderList(&s_translucent1);
        Render__14AglIRenderList(&s_translucent2);
        agxSetDepthBias__Fff(0.0f, 0.0f);
        Render__14AglIRenderList(&s_effects1);
        Render__15AglRenderListUI(&s_ui);
        Render__10AglPrimMgr();
        Render__14AglIRenderList(&s_postPrim);
        PostProcess__19AglRenderTargetBase(target);
    } else {
        Render__14AglIRenderList(&s_opaque);
        Render__14AglIRenderList(&s_panorama);
        Render__14AglIRenderList(&s_preshadow);
        Render__14AglIRenderList(&s_translucent1);
        Render__14AglIRenderList(&s_translucent2);
        Render__14AglIRenderList(&s_effects1);
        Render__15AglRenderListUI(&s_ui);
        Render__10AglPrimMgr();
        Render__14AglIRenderList(&s_postPrim);
    }
}

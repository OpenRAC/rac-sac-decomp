/* Render__15AglRenderListUI -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders the list when the current render target is in mode 2: calls the
 * target's hook with a scaled rectangle, renders the base list, resets the
 * orthographic state and copies the list's first word into the second.
 */

typedef struct AglRenderTargetBase {
    char pad_00[0x0C];                           /* 0x00 */
    void *f0C;                                   /* 0x0C hook object */
    char pad_10[0x20];                           /* 0x10 */
    unsigned char f30;                           /* 0x30 mode */
} AglRenderTargetBase;

typedef struct AglRenderHook {
    char pad_00[0x28];                           /* 0x00 */
    short f28;                                   /* 0x28 offset from the target */
    void (*f2C)(void *, float, float, float, float); /* 0x2C */
} AglRenderHook;

typedef struct AglRenderListUI {
    unsigned int f00;                            /* 0x00 */
    unsigned int f04;                            /* 0x04 */
} AglRenderListUI;

extern AglRenderTargetBase *_12AglRenderMgr$s_pRenderTarget;
extern float D_FE_00225360;
extern void Render__14AglIRenderList(void *list);
extern void ResetRenderOrtho__19AglRenderTargetBase(AglRenderTargetBase *target);

void Render__15AglRenderListUI(AglRenderListUI *self)
{
    AglRenderTargetBase *target = _12AglRenderMgr$s_pRenderTarget;

    if (target->f30 == 2) {
        AglRenderHook *hook = (AglRenderHook *)target->f0C;
        float scale = 10.0f / D_FE_00225360;

        hook->f2C((char *)target + hook->f28, 0.0f, 10.0f, scale, 0.0f);
        Render__14AglIRenderList(self);
        ResetRenderOrtho__19AglRenderTargetBase(target);
        self->f04 = self->f00;
    }
}

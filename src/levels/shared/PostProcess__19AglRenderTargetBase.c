/* Forward the operation to the existing handler. */

extern void Render__24AglPostProcContainerBase(int);

void PostProcess__19AglRenderTargetBase(int argument1)
{
    Render__24AglPostProcContainerBase(*(int *)(argument1 + 0xf8));
}

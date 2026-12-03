/* A target uses the primary surface when unset or already bound to it. */

struct Surface;
struct AglRenderTargetBase {
    unsigned char prefix[0xE0];
    const struct Surface *surface;
};

extern const struct Surface *D_FE_2567F8;

unsigned int UsesPrimarySurface__19AglRenderTargetBase(const struct AglRenderTargetBase *target)
{
    unsigned int primary = 0;

    if (!target->surface || target->surface == D_FE_2567F8)
        primary = 1;
    return primary;
}

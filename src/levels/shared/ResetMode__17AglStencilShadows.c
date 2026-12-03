/* Clear both bytes that hold the current stencil-shadow mode. */

struct AglStencilShadows;

extern unsigned char D_FE_109D40;
extern unsigned char D_FE_109D41;

void ResetMode__17AglStencilShadows(struct AglStencilShadows *self)
{
    D_FE_109D40 = 0;
    D_FE_109D41 = 0;
}

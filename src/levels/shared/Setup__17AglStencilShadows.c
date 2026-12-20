/* Setup__17AglStencilShadows -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the stencil shadow passes: inverts the z-buffer when the z-fail
 * mode is on, then runs the 1-bit alpha or the RGB setup.
 */

struct AglStencilShadows;

extern unsigned char s_zfailMode;
extern unsigned char s_1bitAlphaMethod;

extern void AglStencilShadows_InvertZBuffer__Fv(void);
extern void Setup_1Bit__17AglStencilShadows(struct AglStencilShadows *self);
extern void Setup_RGB__17AglStencilShadows(struct AglStencilShadows *self);

void Setup__17AglStencilShadows(struct AglStencilShadows *self)
{
    if (s_zfailMode != 0) {
        AglStencilShadows_InvertZBuffer__Fv();
    }
    if (s_1bitAlphaMethod != 0) {
        Setup_1Bit__17AglStencilShadows(self);
    } else {
        Setup_RGB__17AglStencilShadows(self);
    }
}

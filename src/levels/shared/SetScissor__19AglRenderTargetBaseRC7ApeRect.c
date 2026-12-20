/* SetScissor__19AglRenderTargetBaseRC7ApeRect -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a 16-bit rectangle into the render target's scissor field, then
 * clamps the two far edges to the limits held in the global state block.
 */

struct ApeRect {
    unsigned short v[4];           /* left, top, right, bottom */
};

struct AglRenderTargetBase {
    unsigned char pad_00[0x48];
    unsigned short scissor[4];     /* 0x48 */
};

struct AglGlobals {
    unsigned char pad_00[4];
    unsigned short clipMaxX;       /* 0x04 */
    unsigned short clipMaxY;       /* 0x06 */
};

extern struct AglGlobals gaglGlobals;

void SetScissor__19AglRenderTargetBaseRC7ApeRect(struct AglRenderTargetBase *self, const struct ApeRect *rect)
{
    unsigned short *s = self->scissor;

    s[0] = rect->v[0];
    s[1] = rect->v[1];
    s[2] = rect->v[2];
    s[3] = rect->v[3];
    self->scissor[2] = (self->scissor[2] < gaglGlobals.clipMaxX) ? self->scissor[2] : gaglGlobals.clipMaxX;
    self->scissor[3] = (self->scissor[3] < gaglGlobals.clipMaxY) ? self->scissor[3] : gaglGlobals.clipMaxY;
}

/* SetMode__17AglStencilShadows28AglPs2StencilShadowModeFlags -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits the mode flags into the z-fail switch (bit 0) and the 1-bit alpha
 * switch (bit 1).
 */

struct AglStencilShadows;

extern unsigned char s_zfailMode;
extern unsigned char s_1bitAlphaMethod;

void SetMode__17AglStencilShadows28AglPs2StencilShadowModeFlags(struct AglStencilShadows *self, int flags)
{
    s_zfailMode = flags & 1;
    s_1bitAlphaMethod = (flags >> 1) & 1;
}

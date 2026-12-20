/* HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi -- 132 bytes. FE.REL 0x02E4F8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3D; 5 of 33 words differ.
 * The edge arithmetic matches. The four narrowing shifts of the corner
 * values are emitted in a different order, and one outgoing stack-argument
 * store lands in a different place relative to them. Retail narrows the
 * bottom edge first, then stores the stack argument, then the left, top and
 * right edges; the compiled code narrows the right edge first and the
 * bottom second. Mismatch class is instruction scheduling.
 *
 * Forwards a rectangle given by centre and size to the corner-based texture
 * draw. It converts the centre and size into four corner coordinates and
 * passes the remaining four unsigned short values and the final word
 * through unchanged.
 *
 * Reopen with a form that evaluates the bottom-edge expression before the
 * right-edge expression in the call, for example by naming the bottom edge
 * in its own statement ahead of the right edge, since the only mismatch is
 * the order of those narrowing shifts and the stack-argument store that
 * retail places between them.
 */
typedef struct AglTexture AglTexture;

extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *tex, short x0, short y0, short x1, short y1,
                                                                    unsigned short a, unsigned short b, unsigned short c,
                                                                    unsigned short d, unsigned int e);

void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(AglTexture *tex, short x, short y,
                                                           unsigned short width, unsigned short height,
                                                           unsigned short a, unsigned short b,
                                                           unsigned short c, unsigned short d,
                                                           unsigned int e)
{
    short half_width = width >> 1;
    short half_height = height >> 1;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(tex, (short)(x - half_width), (short)(y - half_height),
                                                            (short)(half_width + x), (short)(half_height + y), a, b, c, d, e);
}

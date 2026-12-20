/* HUD_DrawTextureSimple__FP10AglTexturessUsUsUi -- 104 bytes. FE.REL 0x02E5D0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x35; 4 of 26 words differ.
 * Everything matches except the order of the four narrowing shifts applied
 * to the corner values before the call: retail narrows the bottom edge
 * first and the right edge last, while the compiled code narrows the right
 * edge first. Mismatch class is instruction scheduling of the
 * sign-extension sequence.
 *
 * Draws a texture rectangle centred on the given x and y, taking a full
 * width and height. It halves the size, builds the corner coordinates, and
 * forwards them with the texture pointer and an extra value to the
 * corner-based texture draw.
 *
 * Reopen with the same idea as the rectangle sibling: a form that evaluates
 * or names the bottom and top edges before the right and left edges, or one
 * with no named half-size temporaries, so that the right-edge value is
 * created last. A match found for either sibling should be tried on the
 * other, since both show the same shift ordering.
 */
struct AglTextures;

extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTextures *tex, short left, short top, short right, short bottom, unsigned int extra);

void HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(struct AglTextures *tex, short x, short y, unsigned short width, unsigned short height, unsigned int extra)
{
    int hw = (unsigned short)width >> 1;
    int hh = (unsigned short)height >> 1;
    int xx = x;
    int yy = y;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(tex, xx - hw, yy - hh, hw + xx, hh + yy, extra);
}

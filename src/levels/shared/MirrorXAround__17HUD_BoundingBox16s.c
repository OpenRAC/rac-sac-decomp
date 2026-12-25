/* MirrorXAround__17HUD_BoundingBox16s -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the box by the distance from its left side to a vertical axis and
 * doubles its right side.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

void MirrorXAround__17HUD_BoundingBox16s(HUD_BoundingBox16 *self, short axis)
{
    short offset = axis - self->left;

    self->left += offset;
    self->right += self->right;
}

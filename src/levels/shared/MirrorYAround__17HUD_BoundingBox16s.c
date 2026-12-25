/* MirrorYAround__17HUD_BoundingBox16s -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the top of the box by its distance from the left side and adds the
 * right side to the bottom. The axis passed in is not used.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

void MirrorYAround__17HUD_BoundingBox16s(HUD_BoundingBox16 *self, short axis)
{
    short offset = self->top - self->left;

    self->top += offset;
    self->bottom += self->right;
}

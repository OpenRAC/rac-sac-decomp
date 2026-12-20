/* IsBoxInsideThisBox__17HUD_BoundingBox16P17HUD_BoundingBox16 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether the other bounding box lies inside this one along the
 * four stored bounds, returning 1 when it does and 0 otherwise.
 */
typedef struct HUD_BoundingBox {
    int f00;                /* 0x00 */
    int f04;                /* 0x04 */
    int f08;                /* 0x08 */
    int f0C;                /* 0x0C */
} HUD_BoundingBox;

int IsBoxInsideThisBox__17HUD_BoundingBox16P17HUD_BoundingBox16(HUD_BoundingBox *self, HUD_BoundingBox *other)
{
    int inside;

    if (other == 0) {
        return 0;
    }
    inside = 0;
    if (other->f04 >= self->f04 && other->f0C <= self->f0C && other->f00 >= self->f00) {
        inside = other->f08 <= self->f08;
    }
    return inside;
}

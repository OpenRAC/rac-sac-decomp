/* ConstrainBoxTo__17HUD_BoundingBox16P17HUD_BoundingBox16 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clamps a HUD bounding box so that it lies inside another box: the first and
 * second fields take the larger of the two, the third and fourth the smaller.
 */

typedef struct HUD_BoundingBox {
    int f00;    /* +0x00 */
    int f04;    /* +0x04 */
    int f08;    /* +0x08 */
    int f0C;    /* +0x0C */
} HUD_BoundingBox;

void ConstrainBoxTo__17HUD_BoundingBox16P17HUD_BoundingBox16(HUD_BoundingBox *self, HUD_BoundingBox *other)
{
    self->f00 = (self->f00 < other->f00) ? other->f00 : self->f00;
    self->f08 = (other->f08 < self->f08) ? other->f08 : self->f08;
    self->f04 = (self->f04 < other->f04) ? other->f04 : self->f04;
    self->f0C = (other->f0C < self->f0C) ? other->f0C : self->f0C;
}

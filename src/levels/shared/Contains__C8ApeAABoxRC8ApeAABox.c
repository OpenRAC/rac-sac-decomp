/* Contains__C8ApeAABoxRC8ApeAABox -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the other box lies entirely inside this box on all three
 * axes.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Intersects__C8ApeAABoxRC8ApeAABox.c.
 */

struct ApeAABox {
    float minimum[4];
    float maximum[4];
};

unsigned int Contains__C8ApeAABoxRC8ApeAABox(
    const struct ApeAABox *self, const struct ApeAABox *other)
{
    if (other->minimum[0] >= self->minimum[0] &&
        other->maximum[0] <= self->maximum[0] &&
        other->minimum[1] >= self->minimum[1] &&
        other->maximum[1] <= self->maximum[1] &&
        other->minimum[2] >= self->minimum[2] &&
        other->maximum[2] <= self->maximum[2])
        return 1;
    return 0;
}

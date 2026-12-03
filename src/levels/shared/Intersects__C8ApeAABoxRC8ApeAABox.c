/* Return whether the two axis-aligned boxes overlap or touch. */

struct ApeAABox {
    float minimum[4];
    float maximum[4];
};

unsigned int Intersects__C8ApeAABoxRC8ApeAABox(
    const struct ApeAABox *self, const struct ApeAABox *other)
{
    unsigned int intersects = 0;

    if (self->minimum[0] <= other->maximum[0] &&
        other->minimum[0] <= self->maximum[0] &&
        self->minimum[1] <= other->maximum[1] &&
        other->minimum[1] <= self->maximum[1] &&
        self->minimum[2] <= other->maximum[2] &&
        other->minimum[2] <= self->maximum[2])
        intersects = 1;
    return intersects;
}

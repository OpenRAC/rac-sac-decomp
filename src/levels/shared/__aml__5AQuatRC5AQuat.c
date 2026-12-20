/* __aml__5AQuatRC5AQuat -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * AQuat operator*= (const AQuat &): multiplies the quaternion in place by the
 * argument (x, y, z, w order) and returns the updated quaternion.
 *
 * Adapted from LEVEL_01 shared/LEVEL_01_122C60.c.
 */

typedef struct AQuat {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} AQuat;

AQuat *__aml__5AQuatRC5AQuat(AQuat *self, const AQuat *rhs)
{
    float ox;
    float oy;
    float oz;
    float ow;

    ox = (self->w * rhs->x + self->x * rhs->w + self->y * rhs->z) - self->z * rhs->y;
    oy = (self->w * rhs->y - self->x * rhs->z) + self->y * rhs->w + self->z * rhs->x;
    oz = ((self->w * rhs->z + self->x * rhs->y) - self->y * rhs->x) + self->z * rhs->w;
    ow = ((self->w * rhs->w - self->x * rhs->x) - self->y * rhs->y) - self->z * rhs->z;
    self->x = ox;
    self->y = oy;
    self->z = oz;
    self->w = ow;
    return self;
}

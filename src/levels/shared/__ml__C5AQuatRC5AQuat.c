/* __ml__C5AQuatRC5AQuat -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * AQuat operator* (const AQuat &) const: returns the product of two quaternions
 * (x, y, z, w order).
 */

typedef struct AQuat {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
    float w;                                /* 0xC */
} AQuat;

AQuat *__ml__C5AQuatRC5AQuat(AQuat *out, const AQuat *self, const AQuat *rhs)
{
    float ox;
    float oy;
    float oz;
    float ow;

    ox = (self->w * rhs->x + self->x * rhs->w + self->y * rhs->z) - self->z * rhs->y;
    oy = (self->w * rhs->y - self->x * rhs->z) + self->y * rhs->w + self->z * rhs->x;
    oz = ((self->w * rhs->z + self->x * rhs->y) - self->y * rhs->x) + self->z * rhs->w;
    ow = ((self->w * rhs->w - self->x * rhs->x) - self->y * rhs->y) - self->z * rhs->z;
    out->x = ox;
    out->y = oy;
    out->z = oz;
    out->w = ow;
    return out;
}

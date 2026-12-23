/* Normalize__5AQuat -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the quaternion to unit length and returns it.
 */

typedef struct AQuat {
    float x;                                /* 0x0 */
    float y;                                /* 0x4 */
    float z;                                /* 0x8 */
    float w;                                /* 0xC */
} AQuat;

extern float InvLength__5AMathRC5AQuat(const AQuat *q);

static __inline__ void Set(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void Copy(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Scale(AQuat *out, const AQuat *q, float s)
{
    AQuat product;

    Set(&product, q->x * s, q->y * s, q->z * s, q->w * s);
    Copy(out, &product);
}

AQuat *Normalize__5AQuat(AQuat *self)
{
    AQuat unit;

    Scale(&unit, self, InvLength__5AMathRC5AQuat(self));
    Copy(self, &unit);
    return self;
}

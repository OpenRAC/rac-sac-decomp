/* WeightedAverageAccumulate__24ApeAnimChannelQuaternionP5AQuatf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the channel's key by the given weight and accumulates it, negated
 * when it lies in the opposite hemisphere of the running sum. The product is
 * stored in a temporary and then copied; the stored temporary is never read
 * again, as in the original.
 */

typedef struct AQuat {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} AQuat;

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x30];
    AQuat key;              /* 0x30 */
} ApeAnimChannelQuaternion;

extern float Dot__5AMathRC5AQuatT1(const AQuat *a, const AQuat *b);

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

    product.x = q->x * s;
    product.y = q->y * s;
    product.z = q->z * s;
    product.w = q->w * s;
    Copy(out, &product);
}

static __inline__ void Set(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void Add(AQuat *q, const AQuat *other)
{
    Set(q, q->x + other->x, q->y + other->y, q->z + other->z, q->w + other->w);
}

static __inline__ void Subtract(AQuat *q, const AQuat *other)
{
    Set(q, q->x - other->x, q->y - other->y, q->z - other->z, q->w - other->w);
}

void WeightedAverageAccumulate__24ApeAnimChannelQuaternionP5AQuatf(
    ApeAnimChannelQuaternion *self, AQuat *sum, float weight)
{
    AQuat scaled;

    Scale(&scaled, &self->key, weight);
    if (Dot__5AMathRC5AQuatT1(sum, &scaled) < 0.0f) {
        Subtract(sum, &scaled);
    } else {
        Add(sum, &scaled);
    }
}

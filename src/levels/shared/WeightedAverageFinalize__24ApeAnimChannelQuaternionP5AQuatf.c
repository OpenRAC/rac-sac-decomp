/* WeightedAverageFinalize__24ApeAnimChannelQuaternionP5AQuatf -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the normalized sum of the weighted rotations, when any weight was added, and marks the channel as
 * changed.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

typedef struct AQuat { float x, y, z, w; } AQuat;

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

static __inline__ float InvLength(const AQuat *q)
{
    return EeRsqrt(1.0f, q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
}

static __inline__ AQuat *Normalize(AQuat *out, const AQuat *in)
{
    Scale(out, in, InvLength(in));
    return out;
}

typedef struct ApeAnimChannelQuaternion {
    char pad_00[4];
    struct AMtx *target;            /* 0x04 */
    char pad_08[4];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1B];
    unsigned int semantic;          /* 0x28 */
    char pad_2C[4];
    AQuat value;                    /* 0x30 */
    AQuat rest;                     /* 0x40 */
} ApeAnimChannelQuaternion;

void WeightedAverageFinalize__24ApeAnimChannelQuaternionP5AQuatf(ApeAnimChannelQuaternion *self, const AQuat *accum, float weight)
{
    if (weight != 0.0f) {
        AQuat unit;

        Copy(&self->value, Normalize(&unit, accum));
    }
    self->dirty = 1;
}

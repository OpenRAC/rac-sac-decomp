/* AdditiveAccumulate__24ApeAnimChannelQuaternionP5AQuatf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the rotation from the default key to the current key on the shorter
 * arc, moves from the identity towards it by the weight and applies the result
 * to the accumulated rotation.
 * The retail code also stores quaternions on the stack that it never reads back:
 * a copy of the divided conjugate, the negated rotation (twice), the difference (twice), the
 * scaled step and a copy of the blended sum.
 */

typedef struct AQuat {
    float x, y, z, w;
} __attribute__((aligned(16))) AQuat;

typedef struct ApeAnimChannelQuaternion {
    char pad_00[0x30];
    AQuat key;                      /* 0x30: current key */
    AQuat defaultKey;               /* 0x40 */
} ApeAnimChannelQuaternion;

extern const AQuat _10AQuatConst$IDENT;

extern AQuat __ml__C5AQuatRC5AQuat(const AQuat *a, const AQuat *b);

static __inline__ AQuat *CopyQuat(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
    return out;
}

static __inline__ float Dot(const AQuat *a, const AQuat *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

static __inline__ AQuat *Set(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
    return q;
}

static __inline__ AQuat *Conjugate(AQuat *out, const AQuat *q)
{
    return Set(out, -q->x, -q->y, -q->z, q->w);
}

static __inline__ AQuat *Negate(AQuat *out, const AQuat *q)
{
    AQuat result;

    result.x = -q->x;
    result.y = -q->y;
    result.z = -q->z;
    result.w = -q->w;
    return CopyQuat(out, &result);
}

#define DIVIDE_COMPONENTS(out, q, s) \
    (out).x = (q)->x / (s); \
    (out).y = (q)->y / (s); \
    (out).z = (q)->z / (s); \
    (out).w = (q)->w / (s)

static __inline__ AQuat *Divide(AQuat *out, const AQuat *q, float s)
{
    AQuat result;

    DIVIDE_COMPONENTS(result, q, s);
    return CopyQuat(out, &result);
}

static __inline__ AQuat *Scale(AQuat *out, const AQuat *q, float s)
{
    AQuat result;

    result.x = q->x * s;
    result.y = q->y * s;
    result.z = q->z * s;
    result.w = q->w * s;
    return CopyQuat(out, &result);
}

static __inline__ AQuat *Add(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x + b->x;
    result.y = a->y + b->y;
    result.z = a->z + b->z;
    result.w = a->w + b->w;
    return CopyQuat(out, &result);
}

static __inline__ AQuat *Subtract(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x - b->x;
    result.y = a->y - b->y;
    result.z = a->z - b->z;
    result.w = a->w - b->w;
    return CopyQuat(out, &result);
}

/* Linear blend from a to b, or to the negated b when that is nearer. */
static __inline__ AQuat *Blend(AQuat *out, const AQuat *a, const AQuat *b, float t)
{
    AQuat nearest;
    AQuat *end = CopyQuat(&nearest, b);

    if (Dot(a, &nearest) < 0.0f) {
        {
            AQuat negated;

            Negate(&negated, &nearest);
            CopyQuat(&nearest, &negated);
        }
    }
    {
        AQuat step;
        AQuat difference;

        Subtract(&difference, end, a);
        Scale(&step, &difference, t);
        return Add(out, a, &step);
    }
}

/* Rotation from the default key to the current key. */
static __inline__ AQuat GetDelta(const ApeAnimChannelQuaternion *self)
{
    AQuat inverse;
    AQuat conjugate;
    float norm = self->defaultKey.x * self->defaultKey.x + self->defaultKey.y * self->defaultKey.y
               + self->defaultKey.z * self->defaultKey.z + self->defaultKey.w * self->defaultKey.w;

    return __ml__C5AQuatRC5AQuat(&self->key, Divide(&inverse, Conjugate(&conjugate, &self->defaultKey), norm));
}

void AdditiveAccumulate__24ApeAnimChannelQuaternionP5AQuatf(ApeAnimChannelQuaternion *self, AQuat *accum, float weight)
{
    AQuat delta = GetDelta(self);

    {
        AQuat result;
        AQuat rotation;

        result = __ml__C5AQuatRC5AQuat(Blend(&rotation, &_10AQuatConst$IDENT, &delta, weight), accum);
        CopyQuat(accum, &result);
    }
}

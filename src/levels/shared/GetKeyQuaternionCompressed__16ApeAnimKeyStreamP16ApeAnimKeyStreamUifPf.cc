/* GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the rotation of a stream of compressed rotation keys at the given time, by a blend
 * of the two keys around it, and returns the index of the later key. A compressed key holds its
 * time in thirtieths of a second and three parts of a unit quaternion as fractions of 65535;
 * the fourth part is worked out from them.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct AQuat {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} __attribute__((aligned(16))) AQuat;

typedef struct QuatKey {
    unsigned short time;            /* 0x00 */
    unsigned short x;               /* 0x02 */
    unsigned short y;               /* 0x04 */
    unsigned short z;               /* 0x06 */
} QuatKey;

typedef struct ApeAnimKeyStream {
    char pad_00[0x10];
    unsigned int keyCount;          /* 0x10 */
    QuatKey *keys;                 /* 0x14 */
} ApeAnimKeyStream;

static __inline__ float KeyTime(const QuatKey *key)
{
    return key->time * 0.033333f;
}

static __inline__ unsigned int FindKey(const ApeAnimKeyStream *stream, const QuatKey *keys,
                                       unsigned int key, float *time, float *elapsed, float *ratio)
{
    while (1) {
        if (key != 0 && *time < KeyTime(&keys[key])) {
            key--;
        } else {
            break;
        }
    }
    while (1) {
        if (key < stream->keyCount - 1 && KeyTime(&keys[key]) <= *time) {
            key++;
        } else {
            break;
        }
    }
    if (KeyTime(&keys[key]) < *time) {
        *time = KeyTime(&keys[key]);
    }
    *elapsed = *time - KeyTime(&keys[key - 1]);
    *ratio = *elapsed / (KeyTime(&keys[key]) - KeyTime(&keys[key - 1]));
    return key;
}

static __inline__ void SetQuat(AQuat *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void CopyQuat(AQuat *self, const AQuat *source)
{
    SetQuat(self, source->x, source->y, source->z, source->w);
}

/* Copy constructor: gives back the object it filled. */
static __inline__ AQuat *ConstructQuat(AQuat *self, const AQuat *source)
{
    CopyQuat(self, source);
    return self;
}

static __inline__ float Dot(const AQuat *a, const AQuat *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

static __inline__ void Negate(AQuat *out, const AQuat *q)
{
    AQuat result;

    SetQuat(&result, -q->x, -q->y, -q->z, -q->w);
    CopyQuat(out, &result);
}

static __inline__ void Subtract(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x - b->x;
    result.y = a->y - b->y;
    result.z = a->z - b->z;
    result.w = a->w - b->w;
    CopyQuat(out, &result);
}

static __inline__ void Scale(AQuat *out, const AQuat *q, float scale)
{
    out->x = q->x * scale;
    out->y = q->y * scale;
    out->z = q->z * scale;
    out->w = q->w * scale;
}

static __inline__ void Add(AQuat *out, const AQuat *a, const AQuat *b)
{
    AQuat result;

    result.x = a->x + b->x;
    result.y = a->y + b->y;
    result.z = a->z + b->z;
    result.w = a->w + b->w;
    CopyQuat(out, &result);
}

/* Blends two rotations along the shorter arc. */
static __inline__ void Blend(AQuat *out, const AQuat *from, const AQuat *to, float ratio)
{
    AQuat end;
    const AQuat *nearest = ConstructQuat(&end, to);

    {
        if (Dot(from, to) < 0.0f) {
            AQuat negated;

            Negate(&negated, to);
            CopyQuat(&end, &negated);
        }
    }
    {
        AQuat step;
        AQuat difference;

        Subtract(&difference, nearest, from);
        Scale(&step, &difference, ratio);
        Add(out, from, &step);
    }
}

static __inline__ float Max(float a, float b)
{
    return a >? b;
}

static __inline__ void KeyValue(AQuat *out, const QuatKey *key)
{
    float x = key->x * 2.0f * (1.0f / 65535.0f) - 1.0f;
    float y = key->y * 2.0f * (1.0f / 65535.0f) - 1.0f;
    float z = key->z * 2.0f * (1.0f / 65535.0f) - 1.0f;

    SetQuat(out, x, y, z, EeSqrt(Max(0.0f, 1.0f - (x * x + y * y + z * z))));
}

extern "C" unsigned int GetKeyQuaternionCompressed__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key,
                                                                          float time, AQuat *out)
{
    QuatKey *keys = stream->keys;
    float elapsed;
    float ratio;
    AQuat result;
    AQuat previous;
    AQuat next;
    const QuatKey *last;

    key = FindKey(stream, keys, key, &time, &elapsed, &ratio);
    last = &keys[key];
    KeyValue(&previous, last - 1);
    KeyValue(&next, last);
    Blend(&result, &previous, &next, ratio);
    CopyQuat(out, &result);
    return key;
}

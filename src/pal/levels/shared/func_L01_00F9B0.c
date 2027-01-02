/* func_L01_00F9B0 -- 1200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shortens the wanted camera distance when a sweep from the target towards
 * the camera hits the world, and raises the flag that says so.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct CamView {
    char pad_00[8];
    float yaw;                      /* 0x08 */
    float pitch;                    /* 0x0C */
    float distance;                 /* 0x10 */
    char pad_14[4];
    unsigned char blocked;          /* 0x18 */
} CamView;

typedef struct CamDriver {
    char pad_000[0x40];
    unsigned char bit_0 : 2;        /* 0x040 */
    unsigned char bit_2 : 1;
    unsigned char bit_3 : 3;
    unsigned char bit_6 : 1;
    char pad_044[0x8C];
    float baseLength;               /* 0x0D0 */
    char pad_0D4[0x1B8];
    float radiusNear;               /* 0x28C */
    float radiusFar;                /* 0x290 */
    char pad_294[0x1C];
    float radiusScale;              /* 0x2B0 */
    float minDistance;              /* 0x2B4 */
} __attribute__((aligned(16))) CamDriver;

extern CamDriver D_L01_002D5BA0;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_L01_00B538(Vec3 *position, Vec3 *direction, const Vec3 *target, float yaw, float pitch, float length);
extern void func_L01_00EA58(Vec3 *start, Vec3 *end, const Vec3 *target, const Vec3 *position, const Vec3 *direction,
                            float scale);
extern float func_L01_00EBE0(const Vec3 *start, const Vec3 *direction, float length, float minimum, float radiusNear,
                             float radiusFar, float margin, float step);
extern void func_L01_00E988(Vec3 *out, const Vec3 *in, const Vec3 *direction, float scale);

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    float x = scale * v->x;
    float y = scale * v->y;
    float z = scale * v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Clamp(float value, float low, float high)
{
    float twice = value + low + fabsf(low - value);
    float limit = high + high;

    return (twice + limit - fabsf(limit - twice)) * 0.25f;
}

static __inline__ CamDriver *GetDriver(void)
{
    return &D_L01_002D5BA0;
}

static __inline__ unsigned char HasBit2(const CamDriver *cam)
{
    return cam->bit_2;
}

static __inline__ unsigned char HasBit6(const CamDriver *cam)
{
    return cam->bit_6;
}

static __inline__ float RadiusScale(float distance)
{
    float ratio = GetDriver()->radiusNear / GetDriver()->radiusFar;

    return ratio + (1.0f - ratio) * (distance / GetDriver()->baseLength);
}

void func_L01_00F9B0(CamView *self, const Vec3 *target)
{
    Vec3 position;
    Vec3 direction;
    Vec3 start;
    Vec3 end;
    Vec3 sweep;
    Vec3 basePosition;
    Vec3 baseDirection;
    Vec3 baseStart;
    Vec3 baseEnd;
    Vec3 offset;
    float scale;
    float baseScale;
    float length;
    float limit;
    float baseLength;
    float radiusNear;
    float radiusFar;
    float margin;
    float inset;
    float hit;

    scale = RadiusScale(self->distance);
    func_L01_00B538(&position, &direction, target, self->yaw, self->pitch, self->distance);
    func_L01_00EA58(&start, &end, target, &position, &direction, scale);
    Subtract(&sweep, &end, &start);
    length = Length(&sweep);
    Scale(&sweep, &sweep, 1.0f / length);
    limit = Max(length, GetDriver()->minDistance);

    baseScale = RadiusScale(GetDriver()->baseLength);
    func_L01_00B538(&basePosition, &baseDirection, target, self->yaw, self->pitch, GetDriver()->baseLength);
    func_L01_00EA58(&baseStart, &baseEnd, target, &basePosition, &baseDirection, baseScale);
    baseLength = Distance(&baseEnd, &baseStart);

    radiusNear = GetDriver()->radiusNear * GetDriver()->radiusScale;
    radiusFar = scale * GetDriver()->radiusFar * GetDriver()->radiusScale;
    if (!HasBit2(GetDriver()) || HasBit6(GetDriver())) {
        margin = 30.0f * (1.0f / 25.0f);
        inset = 1.5f * (30.0f * (1.0f / 25.0f));
    } else {
        margin = 22.5f * (1.0f / 25.0f);
        inset = margin;
    }
    hit = func_L01_00EBE0(&start, &sweep, baseLength, Clamp(limit - inset, GetDriver()->minDistance, baseLength) - 0.1f,
                          radiusNear, radiusFar, 0.1f, 0.01f);
    if (hit < baseLength) {
        self->blocked = 1;
        if (hit < limit) {
            if (margin < limit - hit) {
                hit = limit - margin;
            }
            if (hit < GetDriver()->minDistance) {
                hit = GetDriver()->minDistance;
            }
            AddScaled(&end, &start, &sweep, hit);
            Subtract(&offset, &end, target);
            func_L01_00E988(&offset, &offset, &direction, scale);
            self->distance = Clamp(Length(&offset), GetDriver()->minDistance, GetDriver()->baseLength);
        }
    }
}

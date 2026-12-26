/* func_L01_116B18 -- 1484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how far a spotlight reaches: casts rays along the upper and lower edges of its cone,
 * then along two edges beside the point halfway between the two hits, and keeps the longest one
 * plus the margin of the parameters.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SpotlightParams {
    float tangent;                  /* 0x00 */
    float cosine;                   /* 0x04 */
    float sine;                     /* 0x08 */
    char pad_0C[8];
    float maxLength;                /* 0x14 */
    float margin;                   /* 0x18 */
} SpotlightParams;

typedef struct Spotlight {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    const SpotlightParams *params;  /* 0x30 */
    float length;                   /* 0x34 */
} Spotlight;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern float sqrtf(float x);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);

/* How far a ray gets before it meets the world. */
typedef struct Reach {
    float value;
} Reach;

static __inline__ Reach CastRay(const VEC3 *origin, const VEC3 *dir, float length)
{
    CollSurfaceInfo info;
    Reach distance;

    MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance.value, &info, origin, dir,
        length, 0x4028, 0x4000, 0, 0);
    return distance;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *origin, const VEC3 *dir, float distance)
{
    out->x = origin->x + dir->x * distance;
    out->y = origin->y + dir->y * distance;
    out->z = origin->z + dir->z * distance;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Halfway(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = (a->x + b->x) * 0.5f;
    out->y = (a->y + b->y) * 0.5f;
    out->z = (a->z + b->z) * 0.5f;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Makes a vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

void func_L01_116B18(Spotlight *self)
{
    const SpotlightParams *params = self->params;
    VEC3 dir;
    Reach upper;

    Scale(&dir, &self->forward, params->cosine);
    AddScaled(&dir, &self->up, params->sine);
    upper = CastRay(&self->pos, &dir, params->maxLength);
    {
        VEC3 upperHit;
        Reach lower;

        PointAlong(&upperHit, &self->pos, &dir, upper.value);
        Scale(&dir, &self->forward, params->cosine);
        AddScaled(&dir, &self->up, -params->sine);
        lower = CastRay(&self->pos, &dir, params->maxLength);
        {
            VEC3 lowerHit;
            float length;

            PointAlong(&lowerHit, &self->pos, &dir, lower.value);
            length = *Max(&upper.value, &lower.value);
            if (length > 0.1f) {
                VEC3 middle;
                VEC3 toMiddle;
                VEC3 edge;
                VEC3 side;
                float distance;
                float dot;
                float low;
                float high;
                float ratio;
                Reach reach;
                float cosAngle;
                float offset;
                float width;
                float across;

                Halfway(&middle, &upperHit, &lowerHit);
                Subtract(&toMiddle, &middle, &self->pos);
                distance = Normalize(&toMiddle);
                dot = Dot(&toMiddle, &self->forward);
                low = -1.0f;
                high = 1.0f;
                cosAngle = *Clamp(&dot, &low, &high);
                width = distance * cosAngle * params->tangent;
                ratio = sqrtf(1.0f - cosAngle * cosAngle) * distance / width;
                across = sqrtf(1.0f - ratio * ratio);
                Scale(&edge, &self->forward, params->cosine);
                offset = params->sine * ratio;
                if (lower.value > upper.value)
                    offset = -offset;
                AddScaled(&edge, &self->up, offset);
                Scale(&side, &self->right, params->sine * across);
                Add(&dir, &edge, &side);
                reach = CastRay(&self->pos, &dir, params->maxLength);
                length = *Max(&reach.value, &length);
                Subtract(&dir, &edge, &side);
                reach = CastRay(&self->pos, &dir, params->maxLength);
                length = *Max(&reach.value, &length);
            }
            self->length = length + params->margin;
        }
    }
}

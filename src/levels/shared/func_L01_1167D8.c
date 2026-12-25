/* func_L01_1167D8 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the vertex pairs of a ring of 25 segments: an inner and an outer
 * circle, each with its own radius and height, in 16-bit fixed point. The
 * last pair closes the ring.
 */

typedef struct { short x, y, z; } SVec3;

typedef struct {
    SVec3 inner;            /* 0x00 */
    SVec3 outer;            /* 0x06 */
} RingPair;

extern float cosf(float x);
extern float sqrtf(float x);

#define RING_SEGMENTS 25

static __inline__ void SetScaled(SVec3 *v, float x, float y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_L01_1167D8(RingPair *ring, float innerRadius, float outerRadius, float innerHeight, float outerHeight)
{
    float c = cosf(2.0f * 3.14159265f / RING_SEGMENTS);
    float s = sqrtf(1.0f - c * c);
    float innerX = innerRadius * 32767.0f;
    float innerY = 0.0f;
    float outerX = outerRadius * 32767.0f;
    float outerY = 0.0f;
    int innerZ = innerHeight * 32767.0f;
    int outerZ = outerHeight * 32767.0f;
    RingPair *pair = ring;
    RingPair *end = pair + RING_SEGMENTS;

    do {
        float x, y;

        SetScaled(&pair->inner, innerX, innerY, innerZ);
        SetScaled(&pair->outer, outerX, outerY, outerZ);

        x = c * innerX - s * innerY;
        y = c * innerY + s * innerX;
        innerX = x;
        innerY = y;
        x = c * outerX - s * outerY;
        y = c * outerY + s * outerX;
        outerX = x;
        outerY = y;
        pair++;
    } while (pair != end);

    SetScaled(&pair->inner, innerRadius * 32767.0f, 0.0f, innerZ);
    SetScaled(&pair->outer, outerRadius * 32767.0f, 0.0f, outerZ);
}

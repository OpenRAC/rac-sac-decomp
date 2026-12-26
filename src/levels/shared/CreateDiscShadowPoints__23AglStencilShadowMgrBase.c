/* CreateDiscShadowPoints__23AglStencilShadowMgrBase -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the eight points of the flat disc that stands for the shadow of a round object:
 * a circle of radius 0.5 around the origin, with a fast approximation of sine and cosine.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

extern AVec4 _23AglStencilShadowMgrBase$s_discPoints[8];

/* The angle brought into the range from -pi to pi. */
static __inline__ float WrapAngle(float a)
{
    float half = -3.14159265f;
    float turns;

    if (a >= 0.0f) {
        half = 3.14159265f;
    }
    a += half;
    turns = a * 0.159154943f;
    turns = (int)turns;
    a -= turns * 6.28318531f;
    a -= half;
    return a;
}

static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float magnitude = EeAbs(a);
    float y = a * linear + a * square * magnitude;
    float smooth = 0.225f;

    return y + smooth * (y * EeAbs(y) - y);
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f) {
        a -= 6.28318531f;
    }
    return FastSin(a);
}

void CreateDiscShadowPoints__23AglStencilShadowMgrBase(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        float angle = WrapAngle(i * 45.0f * 0.0174532943f);
        float x = FastSin(angle) * 0.5f;
        float z = FastCos(angle) * 0.5f;

        _23AglStencilShadowMgrBase$s_discPoints[i].x = -x;
        _23AglStencilShadowMgrBase$s_discPoints[i].y = 0.0f;
        _23AglStencilShadowMgrBase$s_discPoints[i].z = z;
    }
}

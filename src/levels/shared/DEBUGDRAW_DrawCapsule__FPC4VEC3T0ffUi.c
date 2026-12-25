/* DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Describes the two end spheres of a debug capsule. The drawing itself is
 * compiled out: the spheres and colours are set and never read, and the w of
 * each centre is copied unset.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;
        float y;
        float z;
        float w;
    } f;
} AVec3;

typedef struct ApeSphere {
    VEC3 center;
    float radius;
} ApeSphere;

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

extern void SetCenter__9ApeSphereRC5AVec3(ApeSphere *self, const AVec3 *center);
extern void SetRadius__9ApeSpheref(ApeSphere *self, float radius);
extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);

/* Widens a VEC3 to the aligned vector; w stays unset. */
static __inline__ void ToAVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 wide;

    wide.f.x = v->x;
    wide.f.y = v->y;
    wide.f.z = v->z;
    out->q = wide.q;
}

static __inline__ void DrawEnd(const VEC3 *position, float radius, unsigned int color)
{
    ApeSphere sphere;
    AVec3 center;

    ToAVec3(&center, position);
    SetCenter__9ApeSphereRC5AVec3(&sphere, &center);
    SetRadius__9ApeSpheref(&sphere, radius);
    {
        ApeRGBA rgba;

        SetARGB__7ApeRGBAUi(&rgba, color);
    }
}

void DEBUGDRAW_DrawCapsule__FPC4VEC3T0ffUi(const VEC3 *start, const VEC3 *end, float startRadius,
                                           float endRadius, unsigned int color)
{
    DrawEnd(start, startRadius, color);
    DrawEnd(end, endRadius, color);
}

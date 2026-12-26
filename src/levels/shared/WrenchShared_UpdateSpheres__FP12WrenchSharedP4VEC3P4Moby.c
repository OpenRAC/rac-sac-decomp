/* WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby -- 1092 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the six spheres with which the wrench hits: one for each of the two outer bones, both moved in the direction
 * from the first bone to the second by three quarters of the length between them, one halfway from each of these to its
 * place in the previous frame, one on a third bone, and one beyond the middle between that one and the second sphere,
 * twice as far from this middle as the first sphere. The second and the third bone are taken at the height of the first.
 * Remembers the two outer spheres for the next frame and returns their radius: a quarter of the length between the two
 * bones, but not more than 0.6.
 *
 * The retail code also copies the two bone positions into the first two spheres and then writes the moved positions over
 * them. A further position stands between the second and the third: nothing uses it, but the stack frame of the retail
 * code has room for it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct WrenchShared {
    char pad_00[0xA8];
    VEC3 lastSphere[2];                     /* 0xA8 */
} WrenchShared;

extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Gives the vector unit length and returns the length it had, or 0 when that is nearly nothing. */
static __inline__ float Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

float WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby(WrenchShared *shared, VEC3 *spheres, Moby *moby)
{
    VEC3 first;
    VEC3 second;
    VEC3 unused;
    VEC3 third;
    MATRIX4 bone;
    MATRIX4 otherBone;
    MATRIX4 *other = &otherBone;
    VEC3 direction;
    float quarter;
    float limit;
    float scale;
    float length;
    float radius;
    const VEC4 *pos;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 4, 1, 0);
    pos = &bone.pos;
    first.x = pos->x;
    first.y = pos->y;
    first.z = pos->z;
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, 15, 1, 0);
    third.x = pos->x;
    third.z = pos->z;
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, other, 10, 1, 0);
    second.x = otherBone.pos.x;
    second.z = otherBone.pos.z;
    second.y = first.y;
    third.y = first.y;
    Subtract(&direction, &second, &first);
    length = Normalize(&direction);
    quarter = length * 0.25f;
    limit = 0.6f;
    radius = *Min(&quarter, &limit);
    scale = quarter * 3.0f;
    spheres[0] = first;
    spheres[1] = second;
    AddScaled(&spheres[0], &first, &direction, scale);
    AddScaled(&spheres[1], &second, &direction, scale);
    spheres[4] = third;
    Add(&spheres[2], &spheres[0], &shared->lastSphere[0]);
    Scale(&spheres[2], 0.5f);
    Add(&spheres[3], &spheres[1], &shared->lastSphere[1]);
    Scale(&spheres[3], 0.5f);
    Add(&spheres[5], &spheres[1], &spheres[4]);
    Scale(&spheres[5], 0.5f);
    Subtract(&direction, &spheres[5], &spheres[0]);
    Scale(&direction, 2.0f);
    Add(&spheres[5], &spheres[5], &direction);
    Copy(&shared->lastSphere[0], &spheres[0]);
    Copy(&shared->lastSphere[1], &spheres[1]);
    return radius;
}

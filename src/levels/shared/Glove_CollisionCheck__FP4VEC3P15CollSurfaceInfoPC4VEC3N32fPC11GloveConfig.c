/* Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes where a thrown glove item is at the given time and casts a ray to
 * that point from the previous one. Returns whether the ray hit, with the
 * hit position in out.
 * As in the retail code, out is written twice before the ray: first with the
 * motion along dir alone, then with gravity added.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;    /* 0x0 */
    char pad_0C[0x4];
    Moby *moby;     /* 0x10 */
    int type;       /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct GloveConfig {
    VEC3 offset;    /* 0x0 */
    float field_0C; /* 0xC */
    float gravity;  /* 0x10 */
    float speed;    /* 0x14 */
} GloveConfig;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Normalize(VEC3 *out, const VEC3 *in)
{
    float length;
    float scale;

    length = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    scale = 1.0f / length;
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return length;
}

int Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig(VEC3 *out, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *up, const VEC3 *dir, const VEC3 *start, float time, const GloveConfig *config)
{
    VEC3 delta;
    float distance;
    float length;

    AddScaled(out, start, dir, config->speed * time);
    AddScaled(out, out, up, config->gravity * -0.5f * time * time);
    Subtract(&delta, out, from);
    length = Normalize(&delta, &delta);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, info, from, &delta, length, 0x78, 0, 0, 0)) {
        AddScaled(out, from, &delta, distance);
        return 1;
    }
    return 0;
}

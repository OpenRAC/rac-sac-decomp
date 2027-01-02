/* func_L03_1335C8 -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps a body by its velocity over a time derived from a record, casts a
 * ray down through the world, and on a usable floor hit moves the body by a
 * delta and reports a distance.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                  /* 0x00 */
    unsigned char flags;          /* 0x0C */
    char pad_0D[0x20 - 0x0D];
} CollSurfaceInfo;

typedef struct StepResult {
    char pad_00[0x3C];
    float duration;               /* 0x3C */
    int kind;                     /* 0x40 */
} StepResult;

typedef struct StepBody {
    char pad_00[0x20];
    VEC3 velocity;                /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                     /* 0x30 */
} StepBody;

typedef struct StepConfig {
    char pad_00[0x28];
    float time;                   /* 0x28 */
    char pad_2C[4];
    float height;                 /* 0x30 */
} StepConfig;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hit, CollSurfaceInfo *info, const VEC3 *pos, float y, int a, int b);
extern float D_L03_00302A44;

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ int IsWalkable(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

int func_L03_1335C8(StepResult *result, StepBody *body, const VEC3 *delta, StepConfig *config)
{
    VEC3 start;
    CollSurfaceInfo info;
    float depth;

    if (config->height <= 1e-5f)
        return 0;
    AddScaled(&start, &body->pos, &body->velocity, config->time * 2.0f);
    start.y += config->height;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&depth, &info, &start, start.y - D_L03_00302A44, 0x838, 0)
        && IsWalkable(&info) && depth <= config->height) {
        Add(&body->pos, &body->pos, delta);
        result->duration = sqrtf(config->height * 2.0f * (10.0f * (1.0f / 25.0f) * (1.0f / 25.0f)));
        result->kind = 3;
        return 1;
    }
    return 0;
}

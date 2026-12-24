/* func_L01_017C08 -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shakes the camera: every shake source within reach adds a random push to the
 * camera offset, then its strength changes by its rate and a source that
 * reaches zero is replaced by the last one.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_011EF0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float inner_radius;
    float outer_radius;
    float low;
    float high;
    float strength;
    float rate;
} ShakeSource;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;                       /* 0x30 */
    float pad_3C;
} Matrix4;

typedef struct {
    char pad_00[0xC];
    Vec3 offset;                    /* 0x0C */
    char pad_18[0x10];
    ShakeSource source[8];          /* 0x28 */
    int count;                      /* 0x148 */
} ShakePool;

extern ShakePool g_cs;
extern Matrix4 g_cam_worldMat;
extern int rand(void);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(Vec3 *out, float a, float b);

static __inline__ Matrix4 *GetCamera(void)
{
    return &g_cam_worldMat;
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *d, float scale, Vec3 *s)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ void Accumulate(Vec3 *d, Vec3 *s)
{
    d->x = d->x + s->x;
    d->y = d->y + s->y;
    d->z = d->z + s->z;
}

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float RandomRange(float low, float high)
{
    float range;

    range = high - low;
    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float first = (float)rand();
    float second = (float)rand();

    MU_RandSeedDirectionVec3__FP4VEC3ff(out, first, second);
}

void func_L01_017C08(void)
{
    ShakeSource *source;
    ShakeSource *end;
    Vec3 delta;
    Vec3 direction;
    Vec3 push;
    float distance;
    float amount;
    float inner;
    float outer;
    float low;
    float high;
    float square;
    Matrix4 *camera;

    camera = GetCamera();
    source = g_cs.source;
    end = source + g_cs.count;
    while (source != end) {
        inner = source->inner_radius;
        Subtract(&delta, &camera->pos, &source->pos);
        square = source->strength * source->strength;
        outer = source->outer_radius;
        low = square * source->low;
        high = square * source->high;
        distance = LengthSquared(&delta);
        if (distance < outer) {
            amount = RandomRange(low, high);
            if (inner < distance)
                amount *= 1.0f - (distance - inner) / (outer - inner);
            RandomDirection(&direction);
            Scale(&push, amount, &direction);
            Accumulate(&g_cs.offset, &push);
        }
        source->strength += source->rate;
        if (source->strength <= 0.0f) {
            end--;
            *source = *end;
        } else {
            source++;
        }
    }
    g_cs.count = end - g_cs.source;
}

/* GCSBOMBER_FleeStateUpdate__FPv -- 656 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the bomber away along its flee direction: it turns toward a point moving
 * ahead of it, speeds up to a limit and rebuilds its matrix; when the time is
 * over or it is no longer visible it is marked for removal.
 *
 * The general orientation helper gets the bomber's own forward vector here, so its
 * closing copy changes nothing and leaves no code in the retail function.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_102D78.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x14];
    float speed_limit;
    float speed_step;
    char pad1C[0x28 - 0x1C];
    float aim_step;
    char pad2C[4];
    float trail_scale;
} Config;

typedef struct {
    char pad00[8];
    Vec3 aim;
    float aim_distance;
    float speed;
    float time_left;
    char pad20[0x60 - 0x20];
    Transform basis;
    Transform offset;
    Transform matrix;
    unsigned char effects;
    unsigned char flags;
    char padF2[0x21C - 0xF2];
    Vec3 target;
    float scale;
    char pad22C[4];
    int active;
    char pad234[4];
    float turn;
    Config *config;
    char pad240[0x454 - 0x240];
    float trail;
} Object;

extern Transform D_L24_003A30A8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(Vec3 *out, const Transform *transform, const Vec3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(Transform *out, Transform *a, Transform *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flags, Transform *transform, float x, float y, float z);

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 9.5367431640625e-07f))
        Scale(out, v, 1.0f / sqrtf(squared));
}

static __inline__ void Orient(Transform *out, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->axis[0], &out->axis[1], forward, up, &out->axis[0]);
    Copy(&out->axis[2], forward);
}

void GCSBOMBER_FleeStateUpdate__FPv(Object *object)
{
    Config *config = object->config;
    Transform *world = &D_L24_003A30A8;
    Vec3 offset;
    Vec3 point;
    Vec3 delta;

    object->aim_distance += config->aim_step;
    Scale(&offset, &object->aim, object->aim_distance);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point, world, &offset);
    Subtract(&delta, &point, &object->matrix.position);
    Normalize(&object->target, &delta);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&object->basis.axis[2], &object->turn, &object->target, 10.0f * (1.0f / 25.0f), 0.716531277f);
    Orient(&object->basis, &object->basis.axis[2], &world->axis[1]);
    object->speed = Min(object->speed + config->speed_step, config->speed_limit);
    AddScaled(&object->basis.position, &object->basis.axis[2], object->speed);
    object->trail = object->speed * config->trail_scale;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&object->matrix, &object->offset, &object->basis);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &object->matrix, object->scale, object->scale, object->scale);
    object->time_left -= 1.0f;
    if (!(object->flags & 2) || object->time_left < 0.0f) {
        object->active = 0;
        object->effects |= 1;
    }
}

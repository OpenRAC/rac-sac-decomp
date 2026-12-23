/* GU_GetFirePos__FP4VEC2PC4VEC3ff -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures how far a target lies along the horizontal view direction, clamps
 * that depth between the two limits and derives the sideways shift from it.
 * The resulting horizontal point is written to the output.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/10_quodrona/LEVEL_10_0165F8.c.
 */

typedef struct {
    float x, y, z;
} V3;

typedef struct {
    float x, z;
} V2;

typedef struct {
    V3 right;
    float w0C;
    V3 up;
    float w1C;
    V3 forward;
    float w2C;
    V3 pos;
} Frame;

extern float sqrtf(float x);
extern unsigned int CAMDRIVER_GetWorldMatrix__Fv(void);
extern float CAMDRIVER_GetDistance__Fv(void);
extern float CAMERA_GetTanHalfFovX__Fv(void);

static __inline__ float NormalizeXZ(V2 *out, V3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->z = scale * v->z;
    return length;
}

static __inline__ void SubV3(V3 *out, V3 *a, V3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ void AddSide(V2 *out, V3 *base, V3 *dir, float amount)
{
    out->x = base->x + dir->x * amount;
    out->z = base->z + dir->z * amount;
}

static __inline__ void AddForward(V2 *out, V2 *dir, float amount)
{
    out->x += dir->x * amount;
    out->z += dir->z * amount;
}

void GU_GetFirePos__FP4VEC2PC4VEC3ff(float low, float high, V2 *out, V3 *target)
{
    Frame *view;
    V3 offset;
    V2 forward;
    float length;
    float depth;
    float distance;
    float shift;

    view = (Frame *)CAMDRIVER_GetWorldMatrix__Fv();
    length = NormalizeXZ(&forward, &view->forward);
    SubV3(&offset, target, &view->pos);
    depth = offset.x * view->forward.x + offset.z * view->forward.z;
    distance = *Clamp(&depth, &low, &high) + CAMDRIVER_GetDistance__Fv();
    shift = CAMERA_GetTanHalfFovX__Fv() * (distance / length);
    if (offset.x * view->right.x + offset.y * view->right.y + offset.z * view->right.z < 0.0f)
        shift = -shift;
    AddSide(out, &view->pos, &view->right, shift * 0.95f);
    AddForward(out, &forward, distance);
}

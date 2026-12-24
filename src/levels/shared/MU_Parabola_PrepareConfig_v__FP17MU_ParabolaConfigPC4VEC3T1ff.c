/* MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the parabola that goes from start to end with the given launch speed
 * under a vertical acceleration, taking the longer of the two flight times.
 * The first coefficient of the quadratic is gravity * 0.25, although the equation
 * of the motion has the square of gravity there: the retail code does the same.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MU_ParabolaConfig {
    float duration;    /* 0x00 */
    VEC3 start;        /* 0x04 */
    VEC3 end;          /* 0x10 */
    VEC3 velocity;     /* 0x1C */
    VEC3 acceleration; /* 0x28 */
} MU_ParabolaConfig;

extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

int MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(
    MU_ParabolaConfig *config, const VEC3 *start, const VEC3 *end,
    float speed, float gravity)
{
    float dx;
    float dy;
    float dz;
    float a;
    float b;
    float c;
    float root;
    float first;
    float second;
    float longest;
    float duration;

    Copy(&config->start, start);
    Copy(&config->end, end);
    Set(&config->acceleration, 0.0f, gravity, 0.0f);
    dx = end->x - start->x;
    dy = end->y - start->y;
    dz = end->z - start->z;
    a = gravity * 0.25f;
    b = dy * gravity - speed * speed;
    c = dx * dx + dy * dy + dz * dz;
    root = sqrtf(b * b - 4.0f * a * c);
    second = (-b + root) / (2.0f * a);
    first = (-b - root) / (2.0f * a);
    longest = *Max(&first, &second);
    duration = sqrtf(longest);
    config->duration = duration;
    config->velocity.x = dx / duration;
    config->velocity.y = dy / duration - gravity * 0.5f * duration;
    config->velocity.z = dz / duration;
    return 1;
}

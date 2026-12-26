/* TRIGGER_ClampSphereInside__FPC7TriggerP4VEC3f -- 1100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a sphere inside a box shaped trigger. The rows of the trigger's matrix are not normalised:
 * the length of a row is half the size of the box along that axis. The matrix is split into three
 * unit axes and a size, the sphere is measured in box space, and the position is pushed back along
 * every axis on which the sphere sticks out. Returns 1 if the sphere was already inside and 0 if it
 * had to be moved. Triggers of any other shape leave the sphere alone and give 1.
 *
 * As in the retail code, the lengths of the axes are cleared before they are set, and copied
 * twice before the limits are taken from them.
 */

struct VEC3 {
    union {
        struct {
            float x, y, z;
        };
        float m[3];
    };
};

struct VEC4 {
    float x, y, z, w;
};

struct Trigger {
    int field_00;
    VEC4 row[4];
    char pad_44[0x44];
    unsigned char kind;
};

extern "C" float sqrtf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Length(const VEC4 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Writes the unit vector and returns the length the vector had. */
static inline float Normalize(VEC3 *out, const VEC4 *v)
{
    float length = Length(v);
    float inv = 1.0f / length;

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return length;
}

static inline void Sub(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void AddScaled(VEC3 *pos, const VEC3 *axis, float amount)
{
    pos->x += axis->x * amount;
    pos->y += axis->y * amount;
    pos->z += axis->z * amount;
}

extern "C" int TRIGGER_ClampSphereInside__FPC7TriggerP4VEC3f(const Trigger *trigger, VEC3 *pos, float radius)
{
    int inside = 1;

    if (trigger->kind == 0) {
        VEC3 axis[3];
        const VEC4 *row = trigger->row;
        VEC3 size;
        VEC3 extent = {
            Normalize(&axis[0], &row[0]),
            Normalize(&axis[1], &row[1]),
            Normalize(&axis[2], &row[2])
        };

        size = extent;

        VEC3 delta;
        VEC3 proj;
        VEC3 limit;

        Sub(&delta, pos, &row[3]);
        proj.x = Dot(&axis[0], &delta);
        proj.y = Dot(&axis[1], &delta);
        proj.z = Dot(&axis[2], &delta);

        limit = size;
        limit.x -= radius;
        limit.y -= radius;
        limit.z -= radius;

        if (proj.x > limit.x) {
            AddScaled(pos, &axis[0], limit.x - proj.x);
            inside = 0;
        } else if (proj.x < -limit.x) {
            AddScaled(pos, &axis[0], -limit.x - proj.x);
            inside = 0;
        }
        if (proj.y > limit.y) {
            AddScaled(pos, &axis[1], limit.y - proj.y);
            inside = 0;
        } else if (proj.y < -limit.y) {
            AddScaled(pos, &axis[1], -limit.y - proj.y);
            inside = 0;
        }
        if (proj.z > limit.z) {
            AddScaled(pos, &axis[2], limit.z - proj.z);
            inside = 0;
        } else if (proj.z < -limit.z) {
            AddScaled(pos, &axis[2], -limit.z - proj.z);
            inside = 0;
        }
    }
    return inside;
}

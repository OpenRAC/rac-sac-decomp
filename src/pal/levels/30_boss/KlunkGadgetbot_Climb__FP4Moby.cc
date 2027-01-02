/* KlunkGadgetbot_Climb__FP4Moby -- 788 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a climbing gadgetbot. It pushes the velocity along the bot's level forward direction
 * with 0.866 of its length added as height, about 41 degrees upward, limits the speed to 6 units
 * per second, and switches the bot to mode 2 once it is one unit above the height where the climb
 * began.
 *
 * As in the retail code, the direction is first built in a cleared temporary and copied, and a
 * velocity over the limit is first normalized and then overwritten with the direction at the
 * limit.
 */

struct VEC3 {
    union {
        struct { float x, y, z; };
        float axis[3];
    };
};
struct VEC4 { float x, y, z, w; };
struct MATRIX4 { VEC4 row[4]; };

struct GadgetbotContent {
    char pad_00[8];
    VEC3 velocity;                  /* 0x08 */
    float startHeight;              /* 0x14 */
};

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    GadgetbotContent *content;      /* 0x58 */
};

extern "C" {
float sqrtf(float x);
}

static inline float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        Scale(out, v, 1.0f / sqrtf(lengthSquared));
    }
}

static inline void NormalizeSelf(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

extern "C" void KlunkGadgetbot_Climb__FP4Moby(Moby *self)
{
    GadgetbotContent *content = self->content;
    VEC3 dir = { self->matrix.row[2].x, 0.0f, self->matrix.row[2].z };
    VEC3 step;

    Normalize(&dir, &dir);
    dir.y = 0.8660254f;
    Normalize(&dir, &dir);
    Scale(&step, &dir, 12.0f * (1.0f / 50.0f) * (1.0f / 50.0f));
    Add(&content->velocity, &content->velocity, &step);
    if (LengthSquared(&content->velocity) > 6.0f * (1.0f / 50.0f) * (6.0f * (1.0f / 50.0f))) {
        NormalizeSelf(&content->velocity);
        Scale(&content->velocity, &dir, 6.0f * (1.0f / 50.0f));
    }
    if (self->matrix.row[3].y - content->startHeight >= 1.0f)
        self->mode = 2;
}

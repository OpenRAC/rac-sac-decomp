/* func_L01_12C5B0 -- 1060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of a particle that rises through the round field of a teleporter: it moves along the
 * field, is sized like a slice of the sphere at its height, is drawn as a line or as a
 * point, and is removed when it leaves the field or when its owner is being deleted.
 */



typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    int flags;                              /* 0x64 */
} Moby;

typedef struct Field {
    VEC3 velocity;                          /* 0x00 */
    float pad_0C[3];
    VEC3 lineDir;                           /* 0x18 */
    Moby *owner;                            /* 0x24 */
} Field;

typedef struct FieldSettings {
    char pad_00[8];
    float minSize;                          /* 0x08 */
    float speed;                            /* 0x0C */
    float radius;                           /* 0x10 */
} FieldSettings;

typedef struct FieldMotion {
    const Field *field;                     /* 0x00 */
    const FieldSettings *settings;          /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    char pad_14[0xC];
    float phase;                            /* 0x20 */
    float phaseStep;                        /* 0x24 */
    unsigned char entering;                 /* 0x28 */
    unsigned char isLine;                   /* 0x29 */
} FieldMotion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    int unk_1C;
    VEC3 end;                               /* 0x20 */
    int unk_2C;
    FieldMotion motion;                     /* 0x30 */
} Particle;

typedef struct WaterLevel {
    float height;                           /* 0x00 */
} WaterLevel;

extern void *g_part_updatingPar;
extern WaterLevel D_L01_002D5B8C;

extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void PAR_UnitDestroy__FPv(void *particle);
/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar) { \
                g_part_updatingPar = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ unsigned char IsNearZero(float x)
{
    float epsilon = 0.00001f;

    if (!(__builtin_fabsf(x) <= epsilon))
        return 0;
    return 1;
}

static __inline__ float Divide(float a, float b)
{
    if (IsNearZero(b))
        return 0.0f;
    return a / b;
}

static __inline__ void SetAlpha(Particle *particle, float alpha)
{
    unsigned int value = fptoui(alpha * 255.0f);

    particle->color = (particle->color & 0xFFFFFF) | (value << 24);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

void func_L01_12C5B0(Particle *self)
{
    FieldMotion *motion = &self->motion;
    const Field *field = motion->field;
    const FieldSettings *settings = motion->settings;
    VEC3 move;
    VEC3 offset;
    float size;
    float radius;

    if (field->owner->flags & 6) {
        DESTROY_PARTICLE(self);
        return;
    }
    Scale(&move, &field->velocity, settings->speed * (1.0f / 25.0f));
    if (motion->isLine) {
        Add(&motion->pos, &motion->pos, &move);
        Subtract(&offset, &motion->pos, &field->owner->pos);
    } else {
        float height;

        Add(&self->pos, &self->pos, &move);
        Subtract(&offset, &self->pos, &field->owner->pos);
        height = __builtin_fabsf(self->pos.y - D_L01_002D5B8C.height);
        if (height <= 0.1f)
            SetAlpha(self, Divide(0.1f, height));
    }
    size = self->size;
    if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z <= settings->radius * settings->radius) {
        if (motion->entering) {
            motion->phase -= motion->phaseStep;
            if (motion->phase < 0.0f) {
                motion->phase = 0.0f;
                motion->entering = 0;
                return;
            }
        } else {
            motion->phase += motion->phaseStep;
            if (motion->phase > 1.0f) {
                DESTROY_PARTICLE(self);
                return;
            }
        }
        radius = settings->radius;
        if (!IsNearZero(radius)) {
            float height = motion->phase * radius;

            size = radius * radius - height * height;
            size = Sqrt(size);
            if (size < settings->minSize)
                size = settings->minSize;
        }
    } else if (!motion->entering) {
        DESTROY_PARTICLE(self);
        return;
    }
    if (motion->isLine) {
        AddScaled(&self->pos, &motion->pos, &field->lineDir, size * 1.2f);
        AddScaled(&self->end, &motion->pos, &field->lineDir, -size * 1.2f);
    } else {
        self->size = size;
    }
}

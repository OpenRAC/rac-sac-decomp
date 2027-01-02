/* AmoeboidSmall_NapalmBubble_PartUpdateOnly__FP9PAR_Group -- 1368 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the sparkling smoke of every napalm bubble particle: a short flame each
 * frame, and now and then a pair of delayed bursts around it.
 * As in the original code, all three points of the triangle are computed or copied,
 * but only the first one is used.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Triangle {
    VEC3 a; /* 0x00 */
    VEC3 b; /* 0x0C */
    VEC3 c; /* 0x18 */
} Triangle;

typedef struct AttachedTriangle {
    Triangle local; /* 0x00 */
    const MATRIX4 *parent; /* 0x24 */
} AttachedTriangle;

typedef struct NapalmBubble {
    char pad_00[0x10];
    AttachedTriangle shape; /* 0x10 */
    char pad_38[0x10];
} NapalmBubble;

typedef struct PAR_Group {
    struct PAR_Group *previous; /* 0x00 */
    struct PAR_Group *next; /* 0x04 */
    void *data; /* 0x08 */
    unsigned short first; /* 0x0C */
    unsigned short count; /* 0x0E */
} PAR_Group;

extern const VEC3 G_UpVector;

extern int rand(void);
extern void VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *in, int count);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(
    unsigned int delay, const VEC3 *position, const VEC3 *velocity, float size, float sizeRate, float life,
    float fadeTime, float drag, float gravity, unsigned int color, float alpha, int blendMode,
    unsigned int texture, float spin, int flag1, int flag2, int arg16);

/* The first three components of a vector. */
static __inline__ const VEC3 *AsVec3(const VEC4 *v)
{
    return (const VEC3 *)v;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Scale(VEC4 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(float range)
{
    return rand() * 4.65661287e-10f * range;
}

static __inline__ float RandomRange(float min, float max)
{
    return min + RandomFloat(max - min);
}

static __inline__ int RandomInt(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

static __inline__ int RandomRangeInt(int min, int max)
{
    return min + RandomInt(max - min + 1);
}

/* Spawns one spark that keeps its size and does not spin. */
static __inline__ void Spawn(unsigned int delay, const VEC3 *position, const VEC3 *velocity, float size, float life,
    float fadeTime, float drag, float gravity, unsigned int color, int blendMode, unsigned int texture)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(
        delay, position, velocity, size, 0.0f, life, fadeTime, drag, gravity, color, 1.0f, blendMode, texture, 0.0f, 1, 0, 0);
}

void AmoeboidSmall_NapalmBubble_PartUpdateOnly__FP9PAR_Group(PAR_Group *head)
{
    PAR_Group *group;

    for (group = head->next; group != head; group = group->next) {
        NapalmBubble *bubble = (NapalmBubble *)group->data + group->first;
        NapalmBubble *end = bubble + group->count;

        do {
            const AttachedTriangle *shape = &bubble->shape;
            const MATRIX4 *parent = shape->parent;
            Triangle world;
            VEC4 position;
            VEC4 velocity;
            float speed;
            float life;
            float size;

            if (parent != 0) {
                VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(&world.a, parent, &shape->local.a, 3);
                AddTo(&world.a, &parent->pos);
            } else {
                Copy3(&world.a, &shape->local.a);
                world.b.x = shape->local.b.x;
                world.b.y = shape->local.b.y;
                world.b.z = shape->local.b.z;
                world.c.x = shape->local.c.x;
                world.c.y = shape->local.c.y;
                world.c.z = shape->local.c.z;
            }
            SetPoint(&position, &world.a);
            position.w = 1.0f;
            speed = RandomRange(0.8f * (1.0f / 25.0f), 1.6f * (1.0f / 25.0f));
            life = RandomRangeInt(7, 9);
            size = RandomRange(0.05f, 0.15f);
            Scale(&velocity, &G_UpVector, speed);
            Spawn(
                0, AsVec3(&position), AsVec3(&velocity), 0.15f, life, life * 0.5f, -0.1f, -0.02f,
                0xFF4080FF, 3, 0x57);
            if (RandomInt(5) == 0) {
                unsigned int delay = RandomInt((int)life);
                VEC4 burst;

                Spawn(
                    2, AsVec3(&position), AsVec3(&velocity), size, life + delay, life * 0.666f, -0.1f, 0.3f * (1.0f / 25.0f),
                    0xFF808080, 1, 0x51);
                burst = (VEC4){
                    position.x + RandomRange(-0.05f, 0.05f),
                    position.y + RandomRange(-0.05f, 0.05f),
                    position.z + RandomRange(-0.05f, 0.05f)
                };
                Spawn(
                    1, (const VEC3 *)&burst, AsVec3(&velocity), size, life + delay, life * 0.666f, 0.05f, 0.3f * (1.0f / 25.0f),
                    0x80808080, 3, 0x51);
            }
        } while (++bubble != end);
    }
}

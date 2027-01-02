/* Acidbomb_SpriteUpdate__FP8Particle -- 2028 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates one flying acid drop that can touch the scenery: moves the drop, casts a ray from
 * its new place in the direction it went and, when it hits the world or a solid object,
 * leaves an acid stain there, throws two small splashes to both sides if the surface is a
 * floor, marks the bomb it came from as having hit something, and removes the drop.
 *
 * As in the retail code, the x and y of the hit point are stored, then overwritten before
 * they are read; the w of the place and of the speed of the splashes is set and never read;
 * the drop gets a new speed, life and update just before it is removed, and its pointer is
 * compared with null after it has been used.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/01_pokitaru/LEVEL_01_1373F8.cc (UpdateAcidDrop).
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyDef {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyDef;

typedef struct MobyType {
    char pad_00[0x10];
    MobyDef *def;                   /* 0x10 */
    char pad_14[0x37];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct BombState {
    char pad_00[0x38];
    int hit;                        /* 0x38 */
} BombState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    BombState *state;               /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    float w;                        /* 0x0C */
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct AcidMotion {
    VEC3 velocity;                  /* 0x00 */
    float life;                     /* 0x0C */
    float fadeAt;                   /* 0x10 */
    float turn;                     /* 0x14 */
    float spin;                     /* 0x18 */
    float growth;                   /* 0x1C */
    float gravity;                  /* 0x20 */
    float drag;                     /* 0x24 */
    char pad_28[8];
    short texture;                  /* 0x30 */
    char pad_32[6];
    Moby *bomb;                     /* 0x38 */
} AcidMotion;

typedef struct Particle {
    void (*update)(struct Particle *self); /* 0x00 */
    int unk_04;                     /* 0x04 */
    unsigned int color;             /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[0xC];
    AcidMotion motion;              /* 0x24 */
} Particle;

extern Particle *D_L30_00246A78;
extern int D_L30_0025CC84;
extern VEC3 D_L30_002C37D8;
extern int rand(void);
extern float sqrtf(float x);
extern int SparkSprite_UpdateInternal__FP8Particle(Particle *self);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info, const VEC3 *pos, const VEC3 *dir, float length, int attributes, int a, int b, unsigned int c);
extern void AcidSplat_SpawnDecal__FiPC4VEC3T1PC15CollSurfaceInfoUiUi(int system, const VEC3 *pos, const VEC3 *side, const CollSurfaceInfo *info, unsigned int column, unsigned int row);
extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int system, const VEC3 *pos, const VEC3 *velocity, float size, float growth, float life, float fade, float turn, float spin, unsigned int color, float alpha, int blend, unsigned int texture, float drag, int a, int b, int c);
extern void PAR_UnitDestroy__FPv(void *unit);
extern void SparkSprite_Update__FP8Particle(Particle *self);

static __inline__ float RandomScaled(float range)
{
    return rand() * 4.65661287e-10f * range;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return RandomScaled(range) + low;
}

static __inline__ int OneIn(int count)
{
    return rand() % count == 0;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    x *= s;
    y *= s;
    z *= s;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Normalize(VEC3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (squared < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(squared);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ int CanStain(const CollSurfaceInfo *info)
{
    unsigned char solid = 0;
    int moby = info->kind == 2;

    if (!moby || (!(info->moby->type->def->flags & 0x400) && (info->moby->type->category == 4 || info->moby->type->category == 6)))
        solid = 1;
    return solid;
}

static __inline__ void Release(Particle *self)
{
    if (self == D_L30_00246A78)
        D_L30_00246A78 = 0;
    else
        PAR_UnitDestroy__FPv(self);
}

/* Releases a particle and clears the pointer to it, as the functions of the game that keep the pointer in memory show. Here nothing reads the cleared pointer. */
#define DELETE_PARTICLE(self) \
    do { \
        if ((self) != 0) { \
            Release(self); \
            (self) = 0; \
        } \
    } while (0)

static __inline__ const VEC3 *GetXyz(const VEC4 *v)
{
    return (const VEC3 *)v;
}

static __inline__ void Splash(Particle *self, const VEC4 *pos, const VEC4 *velocity, float turn)
{
    float size = RandomRange(0.02f, 0.5f);
    unsigned int color = self->color;

    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(1, GetXyz(pos), GetXyz(velocity), size, 0.0025f, 66.0f, 4.0f, turn * 0.03f, 0.01f, color, 1.0f, 3, 0xE9, 0.0f, 1, 0, 0);
}

void Acidbomb_SpriteUpdate__FP8Particle(Particle *self)
{
    AcidMotion *motion = &self->motion;
    VEC3 previous = { self->pos.x, self->pos.y, self->pos.z };

    if (SparkSprite_UpdateInternal__FP8Particle(self)) {
        VEC3 direction;
        CollSurfaceInfo info;
        VEC3 point;
        VEC3 axis;
        VEC3 side;
        VEC4 start;
        VEC4 velocity;
        float distance;
        float length;

        info.kind = 0;
        Sub(&direction, &self->pos, &previous);
        length = Normalize(&direction);
        if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &self->pos, &direction, length, 0x28, 0, 0, 0))
            return;
        if (!(CanStain(&info) & 0xFF))
            return;
        AddScaled(&point, &self->pos, &direction, distance);
        AddScaled(&point, &point, &info.normal, 0.1f);
        axis.x = info.normal.x + 0.333f;
        axis.y = info.normal.y + 0.333f;
        axis.z = info.normal.z + 0.333f;
        Cross(&side, &axis, &info.normal);
        Normalize(&side);
        Scale(&motion->velocity, &info.normal, -0.1f);
        if (info.kind != 0) {
            float slope = __builtin_fabsf(info.normal.y);
            unsigned int column;

            if (slope > 0.9f || slope < 0.1f)
                column = 2;
            else
                column = motion->texture == 0xE9;
            AcidSplat_SpawnDecal__FiPC4VEC3T1PC15CollSurfaceInfoUiUi(D_L30_0025CC84, &point, &side, &info, column, 0);
        }
        motion->life = 25.0f;
        motion->fadeAt = 12.0f;
        motion->gravity = 0.0f;
        self->update = SparkSprite_Update__FP8Particle;
        if (info.normal.y > 0.7f) {
            float turn;
            float speed;
            float lift;
            const VEC3 *camera = &D_L30_002C37D8;

            start.x = point.x + RandomScaled(0.5f) - 0.25f;
            start.y = point.y - RandomScaled(0.5f);
            start.z = point.z + RandomScaled(0.5f) - 0.25f;
            start.w = 1.0f;
            turn = 1.0f;
            if (OneIn(2))
                turn = -1.0f;
            speed = RandomRange(0.01f, 0.04f);
            lift = RandomRange(0.0f, 0.075f);
            velocity.x = (info.normal.x + camera->x) * speed;
            velocity.y = (info.normal.y + camera->y) * lift;
            velocity.z = (info.normal.z + camera->z) * speed;
            velocity.w = 0.0f;
            Splash(self, &start, &velocity, turn);
            start.x = point.x + RandomScaled(0.5f) - 0.25f;
            start.y = point.y - RandomScaled(0.5f);
            start.z = point.z + RandomScaled(0.5f) - 0.25f;
            velocity.x = (info.normal.x - camera->x) * speed;
            velocity.y = (info.normal.y - camera->y) * lift;
            velocity.z = (info.normal.z - camera->z) * speed;
            Splash(self, &start, &velocity, turn);
        }
        if (motion->bomb != 0) {
            BombState *state = motion->bomb->state;

            if (state->hit == 0)
                state->hit = 1;
        }
        DELETE_PARTICLE(self);
    }
}

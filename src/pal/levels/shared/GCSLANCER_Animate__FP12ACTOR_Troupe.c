/* GCSLANCER_Animate__FP12ACTOR_Troupe -- 472 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Animates the lancers of a troupe: their lasers, and the recoil and glow that follow the
 * state of the lasers.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 rows[4]; } MATRIX43;
typedef struct GCSLASER_Type { char data[0x20]; } GCSLASER_Type;

typedef struct GCSLASER_Instance {
    char pad0[0xA0];
    unsigned int state;
    float progress;
} GCSLASER_Instance;

typedef struct GlowConfig {
    char pad0[0x20];
    float width;
    float height;
} GlowConfig;

typedef struct Glow {
    char pad0[0x14];
    const GlowConfig *config;
    VEC3 offset;
    float width;
    float height;
} Glow;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;
    char pad4[0x74];
    MATRIX43 matrix;
    char padA8[0x164];
    float scale;
    char pad210[0xC8];
    Glow glow;
    char pad304[0x28];
    GCSLASER_Instance laser;
} GCSLANCER_Actor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;
    int pad4[2];
    GCSLANCER_Actor **actors;
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    int pad0[2];
    ACTOR_Block *blocks;
} ACTOR_Troupe;

extern GCSLASER_Type g_gcslancer_laser_type;
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void GCSLASER_Update__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3PC7MATRIX3(GCSLASER_Instance *laser, const GCSLASER_Type *type, const VEC3 *position, const MATRIX43 *rotation);

static __inline__ void VecSet(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecScale(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VecMulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ float LaserStrength(const GCSLASER_Instance *laser)
{
    switch (laser->state) {
    case 1:
        return laser->progress;
    case 2:
    case 3:
        return 1.0f;
    case 4:
        return 1.0f - laser->progress;
    case 0:
    default:
        return 0.0f;
    }
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void SetGlowSize(Glow *glow, float width, float height, float t)
{
    glow->width = Lerp(glow->config->width, width, t);
    glow->height = Lerp(glow->config->height, height, t);
}

void GCSLANCER_Animate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ACTOR_Block *block;
    GCSLANCER_Actor *actor;

    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = *block->actors; actor != 0; actor = actor->next) {
            MATRIX43 rotation;
            VEC3 position;
            VEC3 recoil;
            float strength;

            MatrixScale(&rotation, &actor->matrix, 1.0f / actor->scale);
            VecMulAdd(&position, &actor->matrix.rows[3], &actor->matrix.rows[2], 3.3f);
            GCSLASER_Update__FP17GCSLASER_InstancePC13GCSLASER_TypePC4VEC3PC7MATRIX3(&actor->laser, &g_gcslancer_laser_type, &position, &rotation);
            VecSet(&recoil, 0.0f, 0.0f, 10.0f);
            strength = LaserStrength(&actor->laser);
            VecScale(&actor->glow.offset, strength, &recoil);
            SetGlowSize(&actor->glow, 180.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.75f, strength);
        }
    }
}

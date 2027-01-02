/* SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi -- 452 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns one flame particle: position, scaled velocity, rotation, size and the
 * two alphas it fades between over its lifetime.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
struct MATRIX4;

/* What a flame keeps in its particle. */
typedef struct SimpleFlame {
    VEC3 pos;                   /* 0x00 */
    VEC3 velocity;              /* 0x0C */
    float timeLeft;             /* 0x18 */
    float duration;             /* 0x1C */
    float sine;                 /* 0x20 */
    float cosine;               /* 0x24 */
    unsigned int startAlpha;    /* 0x28 */
    unsigned int endAlpha;      /* 0x2C */
    float endSize;              /* 0x30 */
    struct MATRIX4 *matrix;     /* 0x34 */
    float time;                 /* 0x38 */
    float timeStep;             /* 0x3C */
} SimpleFlame;

typedef struct Particle {
    void (*update)(struct Particle *particle); /* 0x00 */
    int pad_04;
    unsigned int color;         /* 0x08 */
    char pad_0C[0xC];
    float size;                 /* 0x18 */
    char pad_1C[8];
    SimpleFlame flame;          /* 0x24 */
} Particle;

extern int g_ParticleTextureHandles[];
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(unsigned int owner, int blend, unsigned short texture, int access, int resolution);
extern void SimpleFlame_Update__FP8Particle(Particle *particle);

static __inline__ void Copy(VEC3 *out, const VEC4 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Scale(VEC3 *out, float s, const VEC4 *v) { out->x = s * v->x; out->y = s * v->y; out->z = s * v->z; }

/* Sine and cosine of an angle between minus and plus half a turn. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(unsigned int owner, const VEC4 *pos,
    const VEC4 *direction, float speed, float size, unsigned int startColor, unsigned int endColor,
    float duration, float endSize, float angle, struct MATRIX4 *matrix, int blend, unsigned int texture)
{
    Particle *particle = PART_EMU_SpawnTypeAInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(owner, blend, g_ParticleTextureHandles[texture], 0, 0);

    if (particle) {
        SimpleFlame *flame = &particle->flame;

        particle->update = SimpleFlame_Update__FP8Particle;
        particle->color = startColor;
        particle->size = size;
        Copy(&flame->pos, pos);
        flame->duration = duration;
        Scale(&flame->velocity, speed, direction);
        SinCos(angle, &flame->sine, &flame->cosine);
        flame->startAlpha = startColor >> 24;
        flame->endAlpha = endColor >> 24;
        flame->endSize = endSize;
        flame->timeLeft = duration;
        flame->matrix = matrix;
        flame->time = 0.0f;
        flame->timeStep = (1.0f / 25.0f) / flame->duration;
    }
}

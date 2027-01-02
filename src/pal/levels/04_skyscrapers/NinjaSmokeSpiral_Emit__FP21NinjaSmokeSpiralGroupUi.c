/* NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi -- 2532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits glows of the smoke spiral around a ninja. Every new glow starts with a random size, life, height and change of
 * radius inside the ranges of the configuration, with a random roll, and at a random place on a circle of the configured
 * radius. It keeps the cosine and sine of the steps by which both angles turn, so that the update never needs the angles
 * themselves.
 *
 * The two functions that follow it belong to another particle system: the comparison that puts the farthest particle first,
 * and the update that ages, moves and turns the particles, stops their fall at the floor, sorts the visible ones by depth
 * and draws them as turned cards. As in the retail code, the size of a particle is first set to its smallest value and
 * overwritten while the particle has its full size or shrinks, and the first texture coordinates are zero divided by the
 * size of the texture.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/MusicNote_Emit__FP14MusicNoteGroupif.c (the update of the particles).
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[3][4];                       /* 0x40 */
    VEC3 eye;                               /* 0x70 */
    float field_7C;
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct Range {
    float min, max;
} Range;

typedef struct NinjaSmokeSpiralConfig {
    Range life;                             /* 0x00 */
    Range size;                             /* 0x08 */
    Range spinStep;                         /* 0x10 */
    Range orbitStep;                        /* 0x18 */
    Range radiusStep;                       /* 0x20 */
    unsigned int color;                     /* 0x28 */
    unsigned int fadeColor;                 /* 0x2C */
    float radius;                           /* 0x30 */
    float maxHeight;                        /* 0x34 */
} NinjaSmokeSpiralConfig;

typedef struct NinjaSmokeSpiralGroup {
    PAR_Group group;                        /* 0x00 */
    void *moby;                             /* 0x14 */
    const NinjaSmokeSpiralConfig *config;   /* 0x18 */
} NinjaSmokeSpiralGroup;

/* One glow of the spiral. It keeps the directions of its angles and of their steps. */
typedef struct NinjaSmokeSpiral {
    float life;                             /* 0x00 */
    float size;                             /* 0x04 */
    float spinCos;                          /* 0x08 */
    float spinSin;                          /* 0x0C */
    float spinStepSin;                      /* 0x10 */
    float spinStepCos;                      /* 0x14 */
    float orbitCos;                         /* 0x18 */
    float orbitSin;                         /* 0x1C */
    float orbitStepSin;                     /* 0x20 */
    float orbitStepCos;                     /* 0x24 */
    float radius;                           /* 0x28 */
    float radiusStep;                       /* 0x2C */
    float height;                           /* 0x30 */
    float lifeStep;                         /* 0x34 */
    unsigned char fading;                   /* 0x38 */
} NinjaSmokeSpiral;

typedef int (*Comparator)(const void *a, const void *b);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern NinjaSmokeSpiral *PAR_Emit__FPiP9PAR_Groupi(int *count, NinjaSmokeSpiralGroup *group, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);
extern void qsort(void *base, unsigned int count, unsigned int width, Comparator comparator);

/* The sine and the cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* A random number between two limits. */
static __inline__ float Random(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.6566128730773926e-10f);
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi(NinjaSmokeSpiralGroup *group, unsigned int wanted)
{
    const NinjaSmokeSpiralConfig *config = group->config;
    int count = 0;
    NinjaSmokeSpiral *list = PAR_Emit__FPiP9PAR_Groupi(&count, group, wanted);
    int i;

    for (i = 0; i < count; i++) {
        NinjaSmokeSpiral *p = &list[i];

        p->life = Random(config->life.min, config->life.max);
        p->size = Random(config->size.min, config->size.max);
        SinCos(Random(-3.14159265f, 3.14159265f), &p->spinSin, &p->spinCos);
        SinCos(Random(config->spinStep.min, config->spinStep.max), &p->spinStepSin, &p->spinStepCos);
        SinCos(Random(-3.14159265f, 3.14159265f), &p->orbitSin, &p->orbitCos);
        SinCos(Random(config->orbitStep.min, config->orbitStep.max), &p->orbitStepSin, &p->orbitStepCos);
        p->radius = config->radius;
        p->radiusStep = Random(config->radiusStep.min, config->radiusStep.max);
        p->lifeStep = 1.0f / 25.0f;
        p->fading = 0;
        p->height = Random(0.0f, config->maxHeight);
    }
}

/* The particle system that follows the emitter in the original file. */
typedef struct Particle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    float shrinkLife;                       /* 0x08: the particle shrinks once its life is below this */
    float shrink;                           /* 0x0C */
    float shrinkStep;                       /* 0x10 */
    float fadeLife;                         /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    VEC3 velocity;                          /* 0x24 */
    unsigned int color;                     /* 0x30 */
    float minSize;                          /* 0x34 */
    float sizeRange;                        /* 0x38 */
    float gravity;                          /* 0x3C */
    float spin;                             /* 0x40 */
    float cosA;                             /* 0x44 */
    float sinA;                             /* 0x48 */
    float drag;                             /* 0x4C */
    float spinDrag;                         /* 0x50 */
    float minSpin;                          /* 0x54 */
    float floorY;                           /* 0x58 */
    float size;                             /* 0x5C */
} Particle;

/* A visible particle and its distance along the view. */
typedef struct SortEntry {
    int depth;                              /* 0x00 */
    Particle *particle;                     /* 0x04 */
} SortEntry;

/* Orders the farthest particle first. */
static int func_L04_16DD40(const void *a, const void *b)
{
    return ((const SortEntry *)b)->depth - ((const SortEntry *)a)->depth;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Moves, turns and sorts the particles, then draws them. */
static int func_L04_16DD50(void *unused, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SortEntry entries[512];
    SortEntry *entry = entries;
    SortEntry *lastEntry = entries + 512;
    int budget = vertexCount / 6;
    const DRAW_RenderContext *render = context->render;
    float eyeX = render->eye.x;
    float eyeY = render->eye.y;
    float eyeZ = render->eye.z;
    float viewX = render->view[2][0];
    float viewY = render->view[2][1];
    float viewZ = render->view[2][2];
    PAR_Group *node;
    const SortEntry *sorted;
    int visible;
    unsigned int size;

    for (node = group->next; node != group; node = node->next) {
        Particle *first, *end, *p;

        if (node->count > budget) {
            node->count = budget;
            if (node->count == 0)
                continue;
        }
        first = (Particle *)node->data + node->first;
        end = first + node->count;
        p = first;
        do {
            float life = p->life;

            p->life = life - p->decay;
            if (p->life <= 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
                continue;
            } else {
                float drag, vx, vy, vz, newX, newY, newZ;
                float x, y, z, depth, angle, cosine, sine, oldCos, oldSin;

                p->size = p->minSize;
                if (life >= p->shrinkLife) {
                    p->size = p->sizeRange + p->minSize;
                } else if (p->shrink > 0.0f) {
                    p->size += p->sizeRange * p->shrink;
                    p->shrink -= p->shrinkStep;
                }
                drag = p->drag;
                vx = p->velocity.x * drag;
                vz = p->velocity.z * drag;
                vy = p->velocity.y - p->gravity;
                newX = p->pos.x + vx;
                newY = p->pos.y + vy;
                newZ = p->pos.z + vz;
                p->velocity.x = vx;
                p->velocity.y = vy;
                p->velocity.z = vz;
                SetVec3(&p->pos, newX, newY, newZ);
                if (vy < 0.0f && newY < p->floorY + p->size) {
                    p->pos.y = p->floorY + p->size;
                    p->velocity.y = 0.0f;
                    p->gravity = 0.0f;
                }
                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                p->spin *= p->spinDrag;
                if (fabsf(p->spin) < fabsf(p->minSpin))
                    p->spin = p->minSpin;
                angle = p->spin;
                cosine = cosf(angle);
                sine = SinFromCos(angle, cosine);
                oldCos = p->cosA;
                oldSin = p->sinA;
                p->cosA = cosine * oldCos - sine * oldSin;
                p->sinA = cosine * oldSin + sine * oldCos;
                depth = (x - eyeX) * viewX + (y - eyeY) * viewY + (z - eyeZ) * viewZ;
                if (depth > 0.1f && entry != lastEntry) {
                    entry->particle = p;
                    entry->depth = (int)(depth * 10000.0f);
                    entry++;
                    budget--;
                }
            }
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (Particle *)node->data;
    }

    visible = entry - entries;
    qsort(entries, visible, sizeof(SortEntry), func_L04_16DD40);
    size = context->width | (context->height << 16);
    for (sorted = entries; sorted != entries + visible; sorted++) {
        Particle *p = sorted->particle;
        unsigned int color = p->color;
        float x = p->pos.x;
        float y = p->pos.y;
        float z = p->pos.z;
        float cosA = p->cosA;
        float sinA = p->sinA;
        float radius = p->size;
        VEC3 pos;

        if (p->life < p->fadeLife) {
            unsigned int alpha = (unsigned int)((float)((color >> 24) & 0xFF) * p->life / p->fadeLife);

            color = (color & 0xFFFFFF) | (alpha << 24);
        }
        pos.x = x;
        pos.y = y;
        pos.z = z;
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
            radius, radius, color, cosA, sinA, 0,
            0.0f / (float)context->width, (float)(size & 0xFFFF) / (float)context->width,
            0.0f / (float)context->height, (float)((size >> 16) & 0xFFFF) / (float)context->height);
    }
    return 0;
}

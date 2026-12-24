/* EmitParticles__FiPC20DEBRIS_SphereEmitteriff -- 2100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits pieces of debris that fly away from a point in every direction, each one with its own size,
 * number of bounces, speed, color, turning axis and cell of the texture.
 * As in the retail code, the emission time and its step are not used, and the step between two cells of
 * the texture and the size of a cell are kept as separate values although they are equal.
 * The smallest radius is a constant zero that the retail code adds as well.
 * The retail code also draws one random number before the loop and never reads it, and it takes the
 * height of the texture from the same width getter as the width.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct DEBRIS_Config {
    float radius;                           /* 0x00 */
    float size0, size1;                     /* 0x04 */
    float speed0, speed1;                   /* 0x0C */
    float gravity;                          /* 0x14 */
    unsigned int bounces0, bounces1;        /* 0x18 */
    float bounce;                           /* 0x20 */
    float friction;                         /* 0x24 */
    unsigned int color0, color1;            /* 0x28 */
    unsigned short rows;                    /* 0x30 */
    unsigned short columns;                 /* 0x32 */
} DEBRIS_Config;

typedef struct DEBRIS_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float groundY;                          /* 0x0C */
    const DEBRIS_Config *config;            /* 0x10 */
} DEBRIS_SphereEmitter;

typedef struct DEBRIS_Particle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float groundY;                          /* 0x20 */
    float gravity;                          /* 0x24 */
    float bounce;                           /* 0x28 */
    float friction;                         /* 0x2C */
    unsigned int uv0;                       /* 0x30 */
    unsigned int uv1;                       /* 0x34 */
    short axis;                             /* 0x38 */
    short bounces;                          /* 0x3A */
} DEBRIS_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ unsigned int PackColor(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int system, const DEBRIS_SphereEmitter *e, int wanted, float age, float step)
{
    int count;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float radiusRange = e->config->radius * 4.656613e-10f;
    float bouncesMin = e->config->bounces0;
    float bouncesRange = (e->config->bounces1 - bouncesMin) * 4.656613e-10f;
    unsigned short rows = e->config->rows;
    unsigned short columns = e->config->columns;
    unsigned int cells = rows * columns;
    float groundY = e->groundY;
    unsigned int texture = PAR_GetSystemMaterial__Fi(system) >> 20;
    unsigned int texWidth = TEXMGR_GetWidth__FUi(texture);
    unsigned int texHeight = TEXMGR_GetWidth__FUi(texture);
    unsigned int stepU = texWidth / columns;
    unsigned int sizeU = stepU;
    unsigned int stepV = texHeight / rows;
    unsigned int sizeV = stepV;
    float bounce = e->config->bounce;
    float friction = e->config->friction;
    float gravity = e->config->gravity;
    unsigned int color0 = e->config->color0;
    unsigned int color1 = e->config->color1;
    float alphaMin = (color0 >> 24) & 0xFF;
    float redMin = color0 & 0xFF;
    float greenMin = (color0 >> 8) & 0xFF;
    float blueMin = (color0 >> 16) & 0xFF;
    float alphaRange = (((color1 >> 24) & 0xFF) - alphaMin) * 4.656613e-10f;
    float redRange = ((color1 & 0xFF) - redMin) * 4.656613e-10f;
    float greenRange = (((color1 >> 8) & 0xFF) - greenMin) * 4.656613e-10f;
    float blueRange = (((color1 >> 16) & 0xFF) - blueMin) * 4.656613e-10f;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    DEBRIS_Particle *parts;
    DEBRIS_Particle *p;
    DEBRIS_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float sizeRand = rand();
            float bouncesRand = rand();
            float speedRand = rand();
            float heightRand = rand();
            float azimuthRand = rand();
            float axisRand = rand();
            float cellRand = rand();
            float colorRand = rand();
            float radius = 0.0f + radiusRange * radiusRand;
            float size = sizeMin + sizeRange * sizeRand;
            unsigned int bounces = (unsigned int)(bouncesMin + bouncesRange * bouncesRand);
            float speed = speedMin + speedRange * speedRand;
            float height = heightRand * (2.0f * 4.656613e-10f) + -1.0f;
            float azimuth = azimuthRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            unsigned int axis = (unsigned int)axisRand >> 28;
            unsigned int cell = ((unsigned int)cellRand >> 15) % cells;
            unsigned int u = cell / rows * stepU;
            unsigned int v = cell % rows * stepV;
            unsigned int u1 = u + sizeU;
            unsigned int v1 = v + sizeV;

            if (axis >= 4) {
                p->axis = axis - 4;
                p->uv0 = u | (v1 << 16);
                p->uv1 = u1 | (v << 16);
            } else {
                p->axis = axis;
                p->uv0 = u | (v << 16);
                p->uv1 = u1 | (v1 << 16);
            }
            {
                float azimuthCosine = cosf(azimuth);
                float azimuthSine = SineOf(azimuth, azimuthCosine);
                float ring = sqrtf(1.0f - height * height);
                float dirX = azimuthCosine * ring;
                float dirY = azimuthSine * ring;
                unsigned int alpha, red, green, blue;

                alpha = (unsigned int)(alphaMin + alphaRange * colorRand);
                red = (unsigned int)(redMin + redRange * colorRand);
                green = (unsigned int)(greenMin + greenRange * colorRand);
                blue = (unsigned int)(blueMin + blueRange * colorRand);
                p->gravity = gravity;
                VEC_Set(&p->pos, centerX + dirX * radius, centerY + dirY * radius, centerZ + height * radius);
                VEC_Set(&p->vel, dirX * speed, dirY * speed, height * speed);
                p->color = PackColor(red, green, blue, alpha);
                p->size = size;
                p->bounces = bounces;
                p->groundY = groundY;
                p->friction = friction;
                p->bounce = bounce;
            }
        }
        wanted -= count;
    }
}

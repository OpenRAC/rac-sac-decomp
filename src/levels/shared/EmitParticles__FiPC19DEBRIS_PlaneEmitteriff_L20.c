/* EmitParticles__FiPC19DEBRIS_PlaneEmitteriff -- 2292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits pieces of debris from a point: every piece starts at a random distance along a
 * random direction inside the cone of the emitter, moves with a random speed on top of the
 * velocity of the emitter, and gets a random life, size, color, axis of rotation and cell
 * of the texture, mirrored for half of the pieces.
 * As in the retail code, the emission time and its step are not used, and the step between two cells of
 * the texture and the size of a cell are kept as separate values although they are equal.
 * The smallest radius is a constant zero that the retail code adds as well. The retail code also draws
 * one random number before the loop without using it, asks for the width of the texture a second time to
 * get its height, clears the direction before it fills it in, and copies it twice before turning it.
 */

/* The coordinates as members or as an array; this file does not use the array. */
typedef struct {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct DEBRIS_Config {
    float radius;                           /* 0x00 */
    float size0, size1;                     /* 0x04 */
    float speed0, speed1;                   /* 0x0C */
    float field_14;                         /* 0x14 */
    unsigned int life0, life1;              /* 0x18 */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
    unsigned int color0, color1;            /* 0x28 */
    unsigned short rows;                    /* 0x30 */
    unsigned short columns;                 /* 0x32 */
} DEBRIS_Config;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 center;                            /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    const MATRIX4 *mtx;                     /* 0x18 */
    float cosine0, cosine1;                 /* 0x1C, cosines of the angles to the axis */
    float field_24;                         /* 0x24 */
    const DEBRIS_Config *config;            /* 0x28 */
} DEBRIS_PlaneEmitter;

typedef struct DEBRIS_Particle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
    float field_28;                         /* 0x28 */
    float field_2C;                         /* 0x2C */
    unsigned int uv0;                       /* 0x30 */
    unsigned int uv1;                       /* 0x34 */
    short axis;                             /* 0x38 */
    short life;                             /* 0x3A */
} DEBRIS_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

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
    dst->u.s.x = x;
    dst->u.s.y = y;
    dst->u.s.z = z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *step)
{
    v->u.s.x += step->u.s.x;
    v->u.s.y += step->u.s.y;
    v->u.s.z += step->u.s.z;
}

void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *e, int wanted, float age, float step)
{
    int count;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float radiusRange = e->config->radius * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    const VEC3 *velocity = &e->velocity;
    unsigned short rows = e->config->rows;
    unsigned short columns = e->config->columns;
    unsigned int cells = rows * columns;
    float field_24 = e->field_24;
    float cosineMin = e->cosine0;
    float cosineRange = (e->cosine1 - cosineMin) * 4.656613e-10f;
    unsigned int texture = PAR_GetSystemMaterial__Fi(system) >> 20;
    unsigned int width = TEXMGR_GetWidth__FUi(texture);
    unsigned int height = TEXMGR_GetWidth__FUi(texture);
    unsigned int stepU = width / columns;
    unsigned int sizeU = stepU;
    unsigned int stepV = height / rows;
    unsigned int sizeV = stepV;
    float field_20 = e->config->field_20;
    float config_24 = e->config->field_24;
    float field_14 = e->config->field_14;
    const MATRIX4 *mtx = e->mtx;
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
    float centerX = e->center.u.s.x;
    float centerY = e->center.u.s.y;
    float centerZ = e->center.u.s.z;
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
            float lifeRand = rand();
            float speedRand = rand();
            float cosineRand = rand();
            float azimuthRand = rand();
            float axisRand = rand();
            float cellRand = rand();
            float colorRand = rand();
            float radius = 0.0f + radiusRange * radiusRand;
            float size = sizeMin + sizeRange * sizeRand;
            unsigned int life = (unsigned int)(lifeMin + lifeRange * lifeRand);
            float speed = speedMin + speedRange * speedRand;
            float cosine = cosineMin + cosineRange * cosineRand;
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
                float sine = sqrtf(1.0f - cosine * cosine);
                VEC3 local, unit;
                VEC3 dir = {azimuthCosine * sine, azimuthSine * sine, cosine};
                unsigned int alpha, red, green, blue;

                unit = dir;
                local = unit;
                VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&dir, mtx, &local);
                alpha = (unsigned int)(alphaMin + alphaRange * colorRand);
                red = (unsigned int)(redMin + redRange * colorRand);
                green = (unsigned int)(greenMin + greenRange * colorRand);
                blue = (unsigned int)(blueMin + blueRange * colorRand);
                p->field_24 = field_14;
                VEC_Set(&p->pos, centerX + dir.u.s.x * radius, centerY + dir.u.s.y * radius, centerZ + dir.u.s.z * radius);
                VEC_Set(&p->vel, dir.u.s.x * speed, dir.u.s.y * speed, dir.u.s.z * speed);
                AddTo(&p->vel, velocity);
                p->color = PackColor(red, green, blue, alpha);
                p->size = size;
                p->life = life;
                p->field_20 = field_24;
                p->field_2C = config_24;
                p->field_28 = field_20;
            }
        }
        wanted -= count;
    }
}

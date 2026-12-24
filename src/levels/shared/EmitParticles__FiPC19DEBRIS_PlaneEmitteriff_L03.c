/* EmitParticles__FiPC19DEBRIS_PlaneEmitteriff -- 5868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits pieces of debris that fly away from a point into a cone around the axis of a matrix, each one
 * with its own size, life, speed, color, turning axis and cell of the texture. The two functions that
 * follow age the decals of a group, color and size them along a ramp and write their quads.
 * As in the retail code, the emission time and its step are not used, and the step between two cells of
 * the texture and the size of a cell are kept as separate values although they are equal.
 * The smallest radius is a constant zero that the retail code adds as well. The retail code also draws
 * one random number before the loop without using it, asks for the width of the texture a second time to
 * get its height, and copies the direction twice before turning it.
 */

/* The coordinates can also be read as an array. */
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

/* One key of a color and size ramp, with the slopes up to the next key. */
typedef struct DECAL_Key {
    float start;                            /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float size;                             /* 0x08 */
    float end;                              /* 0x0C */
    float sizeSlope;                        /* 0x10 */
    float redSlope;                         /* 0x14 */
    float greenSlope;                       /* 0x18 */
    float blueSlope;                        /* 0x1C */
    float alphaSlope;                       /* 0x20 */
} DECAL_Key;

typedef struct DECAL_Config {
    char pad_00[0x10];
    const DECAL_Key *keys;                  /* 0x10 */
} DECAL_Config;

typedef struct Moby {
    MATRIX4 mtx;                            /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct DECAL_CSRampParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Config *config;             /* 0x08 */
    int key;                                /* 0x0C */
    VEC3 frame[3];                          /* 0x10, position and both axes */
    const Moby *parent;                     /* 0x34 */
} DECAL_CSRampParticle;

typedef struct DECAL_CSUVRampParticle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    const DECAL_Config *config;             /* 0x08 */
    int key;                                /* 0x0C */
    VEC3 frame[3];                          /* 0x10, position and both axes */
    const Moby *parent;                     /* 0x34 */
    float u0, v0, u1, v1;                   /* 0x38 */
} DECAL_CSUVRampParticle;

/* One vertex of the stream that the renderers of flat particles fill. */
typedef struct DECAL_Vertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} DECAL_Vertex;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Block;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *m, const VEC3 *v, int count);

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

static __inline__ int IsRemoved(const Moby *moby)
{
    return (moby->flags & 1) == 0;
}

/* Whether the object is removed or in one of the states that count as such. */
static __inline__ int IsInactive(const Moby *moby)
{
    int inactive = 0;

    if ((moby->flags & 0x2E) || IsRemoved(moby)) {
        inactive = 1;
    }
    return inactive;
}

#define SET_VERTEX(vertex, texel, tint, px, py, pz) \
    do { \
        DECAL_Vertex *at = vertex; \
        at->uv = texel; \
        at->color = tint; \
        at->x = px; \
        at->y = py; \
        at->z = pz; \
    } while (0)

/* The strip of four corners; the first and the last one are doubled to join the strips. */
#define PUT_STRIP(out) \
    do { \
        SET_VERTEX(&out[0], uv00, color, x00, y00, z00); \
        SET_VERTEX(&out[1], uv00, color, x00, y00, z00); \
        SET_VERTEX(&out[2], uv01, color, x01, y01, z01); \
        SET_VERTEX(&out[3], uv10, color, x10, y10, z10); \
        SET_VERTEX(&out[4], uv11, color, x11, y11, z11); \
        SET_VERTEX(&out[5], uv11, color, x11, y11, z11); \
    } while (0)

/* Writes the quad of a decal from its position and its two axes. */
static __inline__ void PutQuad(DECAL_Vertex *out, const VEC3 *frame, float size, unsigned int color,
    unsigned int uv00, unsigned int uv01, unsigned int uv10, unsigned int uv11)
{
    float sideX = frame[1].u.s.x * size;
    float sideY = frame[1].u.s.y * size;
    float sideZ = frame[1].u.s.z * size;
    float upX = frame[2].u.s.x * size;
    float upY = frame[2].u.s.y * size;
    float upZ = frame[2].u.s.z * size;
    float leftX = frame[0].u.s.x - sideX;
    float leftY = frame[0].u.s.y - sideY;
    float leftZ = frame[0].u.s.z - sideZ;
    float rightX = frame[0].u.s.x + sideX;
    float rightY = frame[0].u.s.y + sideY;
    float rightZ = frame[0].u.s.z + sideZ;
    float x00 = leftX - upX;
    float y00 = leftY - upY;
    float z00 = leftZ - upZ;
    float x01 = leftX + upX;
    float y01 = leftY + upY;
    float z01 = leftZ + upZ;
    float x10 = rightX - upX;
    float y10 = rightY - upY;
    float z10 = rightZ - upZ;
    float x11 = rightX + upX;
    float y11 = rightY + upY;
    float z11 = rightZ + upZ;

    PUT_STRIP(out);
}

/* The size and the color of a ramp at a moment. */
#define EVALUATE_KEY(key, moment, size, color) \
    { \
        float along = moment - key->start; \
        unsigned int base = key->color; \
        float red, green, blue, alpha; \
        size = key->size + key->sizeSlope * along; \
        red = (base & 0xFF) + key->redSlope * along; \
        green = ((base >> 8) & 0xFF) + key->greenSlope * along; \
        blue = ((base >> 16) & 0xFF) + key->blueSlope * along; \
        alpha = ((base >> 24) & 0xFF) + key->alphaSlope * along; \
        color = PackColor((int)red, (int)green, (int)blue, (int)alpha); \
    }

/* Draws the decals that show the whole texture. */
static int func_L03_1658E0(DECAL_Vertex *vertices, int maxVertices, PAR_Block *group, const void *context)
{
    DECAL_Vertex *next = vertices;
    DECAL_Vertex *limit = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - next;
        DECAL_CSRampParticle *first;
        DECAL_CSRampParticle *end;
        DECAL_CSRampParticle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (DECAL_CSRampParticle *)block->parts + block->first;
        end = first + block->count;
        p = first;
        do {
            unsigned int uv00 = 0;
            unsigned int uv01 = 0x80000000;
            unsigned int uv10 = 0x8000;
            unsigned int uv11 = 0x80008000;
            float time = p->time - p->rate;

            if (time < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                const DECAL_Key *key;
                float moment, size;
                unsigned int color;
                const Moby *parent;

                p->time = time;
                key = &p->config->keys[p->key];
                moment = 1.0f - time;
                if (key->end < moment) {
                    p->key++;
                    key++;
                }
                EVALUATE_KEY(key, moment, size, color);
                parent = p->parent;
                if (parent != 0) {
                    if ((unsigned char)IsInactive(parent)) {
                        p->parent = 0;
                    } else {
                        VEC3 frame[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(frame, &parent->mtx, p->frame, 3);
                        AddTo(&frame[0], (const VEC3 *)&parent->mtx.row[3]);
                        PutQuad(next, frame, size, color, uv00, uv01, uv10, uv11);
                    }
                } else {
                    PutQuad(next, p->frame, size, color, uv00, uv01, uv10, uv11);
                }
                next += 6;
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (DECAL_CSRampParticle *)block->parts;
    }
    return next - vertices;
}

/* Draws the decals that show their own part of the texture. */
static int func_L03_165F70(DECAL_Vertex *vertices, int maxVertices, PAR_Block *group, const void *context)
{
    DECAL_Vertex *next = vertices;
    DECAL_Vertex *limit = vertices + maxVertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = limit - next;
        DECAL_CSUVRampParticle *first;
        DECAL_CSUVRampParticle *end;
        DECAL_CSUVRampParticle *p;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (DECAL_CSUVRampParticle *)block->parts + block->first;
        end = first + block->count;
        p = first;
        do {
            unsigned int uv00 = (unsigned int)p->u0 | ((unsigned int)p->v0 << 16);
            unsigned int uv01 = (unsigned int)p->u0 | ((unsigned int)p->v1 << 16);
            unsigned int uv10 = (unsigned int)p->u1 | ((unsigned int)p->v0 << 16);
            unsigned int uv11 = (unsigned int)p->u1 | ((unsigned int)p->v1 << 16);
            float time = p->time - p->rate;

            if (time < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                const DECAL_Key *key;
                float moment, size;
                unsigned int color;
                const Moby *parent;

                p->time = time;
                key = &p->config->keys[p->key];
                moment = 1.0f - time;
                if (key->end < moment) {
                    p->key++;
                    key++;
                }
                EVALUATE_KEY(key, moment, size, color);
                parent = p->parent;
                if (parent != 0) {
                    if ((unsigned char)IsInactive(parent)) {
                        p->parent = 0;
                    } else {
                        VEC3 frame[3];

                        VEC_MulMat4Vec3ZeroWArray__FP4VEC3PC7MATRIX4PC4VEC3i(frame, &parent->mtx, p->frame, 3);
                        AddTo(&frame[0], (const VEC3 *)&parent->mtx.row[3]);
                        PutQuad(next, frame, size, color, uv00, uv01, uv10, uv11);
                    }
                } else {
                    PutQuad(next, p->frame, size, color, uv00, uv01, uv10, uv11);
                }
                next += 6;
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (DECAL_CSUVRampParticle *)block->parts;
    }
    return next - vertices;
}

/* FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff -- 2324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws drops of goo outward from a section of a sphere. The second routine updates and draws the particles of the system declared next in the module.
 * Adapted from rac-sac-decomp src/levels/11_gondola/GENPAR_AppearPuffEmit__FiPC23GENPAR_AppearPuffConfigPC18GENPAR_PointVolumeiff.c.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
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

extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* Reads the screen center, the culling limits, the scale and the projection matrix of a view. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* rand() goes up to 2^31. */
#define RANDOM_SCALE 4.656613e-10f

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct FlingyGoo_Config {
    float minSize;                          /* 0x00 */
    float maxSize;                          /* 0x04 */
    float minLife;                          /* 0x08 */
    float maxLife;                          /* 0x0C */
    float minSpeed;                         /* 0x10 */
    float maxSpeed;                         /* 0x14 */
    float unk_18;                           /* 0x18 */
    float unk_1C;                           /* 0x1C: lowest value */
    float unk_20;                           /* 0x20: highest value */
    int unk_24;                             /* 0x24 */
} FlingyGoo_Config;

typedef struct FlingyGoo_SphereSectionEmitter {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    char pad_14[0x4];
    float section;                          /* 0x18: largest sine of the pitch */
    const FlingyGoo_Config *config;         /* 0x1C */
} FlingyGoo_SphereSectionEmitter;

typedef struct FlingyGooParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    int unk_20;                             /* 0x20 */
    float size;                             /* 0x24 */
    float unk_28;                           /* 0x28 */
    float unk_2C;                           /* 0x2C */
    int unk_30;                             /* 0x30 */
} FlingyGooParticle;

void FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(int system, int unk, const FlingyGoo_SphereSectionEmitter *emitter, int wanted, float time, float timeStep)
{
    const FlingyGoo_Config *config = emitter->config;
    float minRadius = emitter->minRadius;
    float radiusScale = (emitter->maxRadius - emitter->minRadius) * RANDOM_SCALE;
    float minSize = config->minSize;
    float sizeScale = (config->maxSize - config->minSize) * RANDOM_SCALE;
    float minLife = config->minLife;
    float lifeScale = (config->maxLife - config->minLife) * RANDOM_SCALE;
    float minSpeed = config->minSpeed;
    float speedScale = (config->maxSpeed - config->minSpeed) * RANDOM_SCALE;
    float minSine = -emitter->section;
    float sineScale = (emitter->section + emitter->section) * RANDOM_SCALE;
    float min1C = config->unk_1C;
    float scale1C = (config->unk_20 - config->unk_1C) * RANDOM_SCALE;
    float value18 = config->unk_18;
    int value24 = config->unk_24;
    float centerX = emitter->center.x;
    float centerY = emitter->center.y;
    float centerZ = emitter->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        FlingyGooParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FlingyGooParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random0 = (float)rand();
            float random1 = (float)rand();
            float random2 = (float)rand();
            float random3 = (float)rand();
            float random4 = (float)rand();
            float random5 = (float)rand();
            float random6 = (float)rand();
            float radius = minRadius + radiusScale * random0;
            float size = minSize + sizeScale * random1;
            float life = minLife + lifeScale * random2;
            float speed = minSpeed + speedScale * random3;
            float sinPitch = minSine + sineScale * random4;
            float yaw = random5 * 2.9258362e-09f + -3.1415927f;
            float random1C = min1C + scale1C * random6;
            float cosYaw = cosf(yaw);
            float sinYaw = SinFromCos(yaw, cosYaw);
            float cosPitch = sqrtf(1.0f - sinPitch * sinPitch);
            float dirX = cosYaw * cosPitch;
            float dirZ = sinYaw * cosPitch;
            float decay = 1.0f / life;

            SetVec3(&p->pos, centerX + dirX * radius, centerY + sinPitch * radius, centerZ + dirZ * radius);
            SetVec3(&p->velocity, dirX * speed, sinPitch * speed, dirZ * speed);
            p->size = size;
            p->unk_28 = value18;
            p->unk_2C = random1C;
            p->unk_20 = value24;
            p->unk_30 = unk;
            p->decay = decay;
            p->life = 1.0f - start * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* One corner of a sprite without color, in the layout of the display lists. */
typedef struct PlainVertex {
    unsigned short u, v;                    /* 0x00: in texels */
    short x, y, z;                          /* 0x04 */
} PlainVertex;

static __inline__ void SetPlainVertex(PlainVertex *vertex, int u, int v, int x, int y, int z)
{
    do {
        vertex->u = u;
        vertex->v = v;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
    } while (0);
}

typedef struct GlintConfig {
    char pad_00[0x4];
    float size;                             /* 0x04 */
    float pull;                             /* 0x08: how far the sprite is moved toward the camera */
    float decay;                            /* 0x0C */
} GlintConfig;

typedef struct GlintParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GlintConfig *config;              /* 0x10 */
} GlintParticle;

static int func_L03_172330(PlainVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PlainVertex *v = vertices;
    PlainVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width, height;
    float eyeX, eyeY, eyeZ, centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    eyeX = view->view[3][0];
    eyeY = view->view[3][1];
    eyeZ = view->view[3][2];
    LOAD_FULL_VIEW(view);
    height = context->height;
    width = context->width;
    for (node = group->next; node != group; node = node->next) {
        GlintParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 2) {
            node->count = (vertexEnd - v) / 2;
            if (node->count == 0)
                continue;
        }
        p = (GlintParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const GlintConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz, toEyeX, toEyeY, toEyeZ, distance, half;
            int x0, y0, x1, y1, depth;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            p->life = life;
            toEyeX = eyeX - px;
            toEyeY = eyeY - py;
            toEyeZ = eyeZ - pz;
            distance = toEyeX * toEyeX + toEyeY * toEyeY + toEyeZ * toEyeZ;
            if (distance > 9.5367432e-7f) {
                float pull = config->pull * (1.0f / sqrtf(distance));

                px += toEyeX * pull;
                py += toEyeY * pull;
                pz += toEyeZ * pull;
            }
            half = config->size;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                scaled = half * inv;
                relZ = z * inv;
                relX = x * inv;
                relY = y * inv;
                halfW = scaleX * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                halfH = scaleY * scaled;
                x0 = (int)(screenX - halfW);
                y0 = (int)(screenY - halfH);
                x1 = (int)(screenX + halfW);
                y1 = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            do {
                SetPlainVertex(&v[0], 0, 0, x0, y0, depth);
                SetPlainVertex(&v[1], width, height, x1, y1, depth);
            } while (0);
            v += 2;
next:
            p++;
        } while (p != end);
        node->count = end - ((GlintParticle *)node->data + node->first);
    }
    return v - vertices;
}

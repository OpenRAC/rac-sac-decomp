/* GENPAR_AppearPuffEmit__FiPC23GENPAR_AppearPuffConfigPC18GENPAR_PointVolumeiff -- 2076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the puff that hides an appearing character. The particles stay where they are and turns at a random speed one way or the other. The second routine updates and draws the particles of the system declared next in the module.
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

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* The same with the screen center and the depth column, for the systems that write their sprites themselves. */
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

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_AppearPuffConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0x10];
    float minPitch;                         /* 0x1C */
    char pad_20[0x8];
    float lifeScale;                        /* 0x28 */
    float sizeScale;                        /* 0x2C */
    char pad_30[0xC];
    float pitchScale;                       /* 0x3C */
} GENPAR_AppearPuffConfig;

typedef struct AppearPuffParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_AppearPuffConfig *config;  /* 0x10 */
    float decay;                            /* 0x14 */
    float cosYaw;                           /* 0x18 */
    float sinYaw;                           /* 0x1C */
    float cosPitch;                         /* 0x20 */
    float sinPitch;                         /* 0x24 */
} AppearPuffParticle;

void GENPAR_AppearPuffEmit__FiPC23GENPAR_AppearPuffConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_AppearPuffConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        AppearPuffParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        AppearPuffParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            posX = centerX;
            posY = centerY;
            posZ = centerZ;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * size;
            p->sinYaw = sinYaw * size;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            p->config = config;
            p->life = 1.0f - age * decay;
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

static int func_L11_1579F0(PlainVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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

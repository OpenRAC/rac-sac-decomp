/* GCSSHIELD_SparkUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the sparks of the giant's shield for one frame, pushing them toward or away from the
 * centre of the shield, and draws each one that is on the screen as a 2D card. The dead ones are
 * removed from their block.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[4][4]; } MATRIX4;
typedef struct MATRIX43 MATRIX43;

/* One vertex of the output buffer. */
typedef struct { float f[4]; } PAR_Vertex;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    MATRIX4 projection;                     /* 0x00 */
    char pad_40[0x8C];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* The colour of a spark over its life. */
typedef struct GCSSHIELD_SparkConfig {
    char pad_00[0x44];
    float alpha1;                           /* 0x44 */
    float alpha2;                           /* 0x48 */
    float alpha3;                           /* 0x4C */
    float blue;                             /* 0x50 */
    float blueSlope;                        /* 0x54 */
    float green;                            /* 0x58 */
    float greenSlope;                       /* 0x5C */
    float red;                              /* 0x60 */
    float redSlope;                         /* 0x64 */
} GCSSHIELD_SparkConfig;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
    const GCSSHIELD_SparkConfig *config;    /* 0x14 */
    VEC3 center;                            /* 0x18 */
    float pull;                             /* 0x24 */
    float drag;                             /* 0x28 */
    const MATRIX43 *transform;              /* 0x2C */
} PAR_Group;

typedef struct GCSSHIELD_Spark {
    float life;                             /* 0x00 */
    float lifeStep;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int frame;                     /* 0x24: bits that pick the part of the texture */
} GCSSHIELD_Spark;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a, const MATRIX4 *b);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Makes every value above limit fully opaque. */
static __inline__ int Saturate(int value, int limit)
{
    return value > limit ? 0xFF : value;
}

/* Reads the parts of the projected transform that the culling needs. */
#define LOAD_PROJECTION(transform, render) ({ \
    MATRIX4 m; \
    VEC_MultiplyMatrix4__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&m, transform, &(render)->projection); \
    m00 = m.m[0][0]; \
    m01 = m.m[0][1]; \
    m03 = m.m[0][3]; \
    m10 = m.m[1][0]; \
    m11 = m.m[1][1]; \
    m13 = m.m[1][3]; \
    m20 = m.m[2][0]; \
    m21 = m.m[2][1]; \
    m23 = m.m[2][3]; \
    m30 = m.m[3][0]; \
    m31 = m.m[3][1]; \
    m33 = m.m[3][3]; \
})

void *GCSSHIELD_SparkUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int count, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PAR_Vertex *out = (PAR_Vertex *)data;
    PAR_Vertex *outEnd = out + count;
    const GCSSHIELD_SparkConfig *config = group->config;
    float pull = -group->pull;
    float drag = group->drag;
    float alpha1 = config->alpha1;
    float alpha2 = config->alpha2;
    float alpha3 = config->alpha3;
    float blue = config->blue;
    float blueSlope = config->blueSlope;
    float green = config->green;
    float greenSlope = config->greenSlope;
    float red = config->red;
    float redSlope = config->redSlope;
    float centerX = group->center.x;
    float centerY = group->center.y;
    float centerZ = group->center.z;
    unsigned int mask = context->width | (context->width >> 1) | (context->height << 16) | (context->height << 15);
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *block;

    LOAD_PROJECTION(group->transform, render);
    for (block = group->next; block != group; block = block->next) {
        GCSSHIELD_Spark *p;
        GCSSHIELD_Spark *end;

        /* Each spark needs two vertices of the buffer. */
        if (block->count * 2 > outEnd - out) {
            block->count = (outEnd - out) / 2;
            if (block->count == 0) continue;
        }
        p = (GCSSHIELD_Spark *)block->data + block->first;
        end = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                end--;
                *p = *end;
            } else {
                float oldX = p->pos.x;
                float oldY = p->pos.y;
                float oldZ = p->pos.z;
                float vx = p->velocity.x;
                float vy = p->velocity.y;
                float vz = p->velocity.z;
                float dx = oldX - centerX;
                float dy = oldY - centerY;
                float dz = oldZ - centerZ;
                float distSq = dx * dx + dy * dy + dz * dz;
                float x, y, z, size, sx, sy, w, inv, extent, screenX, screenY;

                p->life = life - p->lifeStep;
                if (distSq > 9.5367431640625e-07f) {
                    float length = sqrtf(distSq);
                    float inverse = 1.0f / length;
                    float scale = pull * inverse;

                    vx += dx * scale;
                    vy += dy * scale;
                    vz += dz * scale;
                }
                x = oldX + vx;
                y = oldY + vy;
                z = oldZ + vz;
                SetVec3(&p->pos, x, y, z);
                SetVec3(&p->velocity, vx * drag, vy * drag, vz * drag);
                size = p->size;
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    sx = x * m00 + y * m10 + z * m20 + m30;
                    sy = x * m01 + y * m11 + z * m21 + m31;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    screenX = sx * inv;
                    screenY = sy * inv;
                    extent = size * inv;
                    screenX = fabsf(screenX);
                    screenY = fabsf(screenY);
                    screenX -= scaleX * extent;
                    screenY -= scaleY * extent;
                    if (limitX < screenX || limitY < screenY) goto next;
                } while (0);
                {
                    VEC3 pos;
                    float life2 = life * life;
                    float life3 = life2 * life;
                    int a = alpha1 * life + alpha2 * life2 + alpha3 * life3;
                    int r = red + life * redSlope;
                    int g = green + life * greenSlope;
                    int b = blue + life * blueSlope;
                    unsigned int color;
                    unsigned int corner0 = p->frame & mask;
                    unsigned int corner1 = (p->frame >> 2) & mask;

                    a = Saturate(a, 0xFE);
                    color = (a << 24) | (r << 16) | (g << 8) | b;
                    SetVec3(&pos, x, y, z);
                    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), size, size, color, 0,
                        (float)(corner0 & 0xFFFF) / context->width, (float)(corner1 & 0xFFFF) / context->width,
                        (float)((corner0 >> 16) & 0xFFFF) / context->height, (float)((corner1 >> 16) & 0xFFFF) / context->height);
                }
            next:
                p++;
            }
        } while (p != end);
        block->count = end - ((GCSSHIELD_Spark *)block->data + block->first);
    }
    return 0;
}

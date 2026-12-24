/* FLASH_AttachedRegisterSystem__FUi -- 992 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the flashes attached to a moving point. The
 * second function ages the oriented flashes of a group, removes the dead ones and writes a colored quad, as a
 * strip of six vertices, for each living one.
 */

typedef struct { float x, y, z; } VEC3;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct FLASH_EmitterConfig {
    float duration;                         /* 0x00 */
    float sizeStart;                        /* 0x04 */
    float sizeEnd;                          /* 0x08 */
    unsigned int colorStart;                /* 0x0C */
    unsigned int colorEnd;                  /* 0x10 */
    int depthOffset;                        /* 0x14 */
    float hold;                             /* 0x18 */
    float rate;                             /* 0x1C */
    float size;                             /* 0x20 */
    float sizeRange;                        /* 0x24 */
    float red;                              /* 0x28 */
    float redRange;                         /* 0x2C */
    float green;                            /* 0x30 */
    float greenRange;                       /* 0x34 */
    float blue;                             /* 0x38 */
    float blueRange;                        /* 0x3C */
    float alphaRange;                       /* 0x40 */
    float fadeScale;                        /* 0x44 */
} FLASH_EmitterConfig;

typedef struct PAR_System {
    int pad_00[4];                          /* 0x00 */
    void (*translate)(PAR_Group *group, const VEC3 *offset); /* 0x10 */
    int pad_14[3];                          /* 0x14 */
} PAR_System;

typedef struct OrientedFlash {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 axisX;                             /* 0x10 */
    VEC3 axisY;                             /* 0x1C */
    VEC3 offset;                            /* 0x28 */
    const FLASH_EmitterConfig *config;      /* 0x34 */
} OrientedFlash;

typedef struct FlashVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} FlashVertex;

extern float fabsf(float x);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *out, int limit, const PAR_Group *group, const void *context),
    int size, int first, int second, void (*callback)(PAR_Group *group));
extern void PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

extern int D_L01_00171170(void *out, int limit, const PAR_Group *group, const void *context);
int func_L01_001715D0(FlashVertex *out, int limit, const PAR_Group *group, const void *context);

void FLASH_AttachedRegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L01_00171170, 0x10, 0, -1, 0);
    PAR_RegisterSystem__FPC10PAR_System(&system);
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

#define PUT_VERTEX(vertex, texture, tint, px, py, pz) \
    do { \
        FlashVertex *v = (vertex); \
\
        v->uv = (texture); \
        v->color = (tint); \
        v->x = (px); \
        v->y = (py); \
        v->z = (pz); \
    } while (0)

/* A quad as a strip: the first and the last corner are doubled. */
#define PUT_QUAD(vertex, tint) \
    do { \
        unsigned int uv1 = 0x80000000; \
        unsigned int uv2 = 0x8000; \
        unsigned int uv3 = 0x80008000; \
\
        PUT_VERTEX(&(vertex)[0], 0, tint, x0, y0, z0); \
        PUT_VERTEX(&(vertex)[1], 0, tint, x0, y0, z0); \
        PUT_VERTEX(&(vertex)[2], uv1, tint, x1, y1, z1); \
        PUT_VERTEX(&(vertex)[3], uv2, tint, x2, y2, z2); \
        PUT_VERTEX(&(vertex)[4], uv3, tint, x3, y3, z3); \
        PUT_VERTEX(&(vertex)[5], uv3, tint, x3, y3, z3); \
    } while (0)

int func_L01_001715D0(FlashVertex *out, int limit, const PAR_Group *group, const void *context)
{
    FlashVertex *vertex = out;
    FlashVertex *end = out + limit;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        OrientedFlash *p;
        OrientedFlash *last;
        int room = end - vertex;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (OrientedFlash *)block->data + block->first;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FLASH_EmitterConfig *config = p->config;
                float x, y, z, size, xx, xy, xz, yx, yy, yz;
                float rightX, rightY, rightZ, leftX, leftY, leftZ;
                float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
                const VEC3 *axisX = &p->axisX;
                const VEC3 *axisY = &p->axisY;
                float level, red, green, blue, alpha;
                unsigned int color;

                x = p->pos.x + p->offset.x * life;
                y = p->pos.y + p->offset.y * life;
                z = p->pos.z + p->offset.z * life;
                p->life = life - config->rate;
                size = config->size + config->sizeRange * life;
                level = MinFloat(config->fadeScale * life, 1.0f);
                red = config->red + config->redRange * level;
                green = config->green + config->greenRange * level;
                blue = config->blue + config->blueRange * level;
                alpha = config->alphaRange * level;
                color = (int)alpha << 24;
                color |= (int)blue << 16;
                color |= (int)green << 8;
                color |= (int)red;
                xx = axisX->x * size;
                xy = axisX->y * size;
                xz = axisX->z * size;
                yx = axisY->x * size;
                yy = axisY->y * size;
                yz = axisY->z * size;
                leftX = x - xx;
                leftY = y - xy;
                leftZ = z - xz;
                rightX = x + xx;
                rightY = y + xy;
                rightZ = z + xz;
                x0 = leftX - yx;
                y0 = leftY - yy;
                z0 = leftZ - yz;
                x1 = leftX + yx;
                y1 = leftY + yy;
                z1 = leftZ + yz;
                x2 = rightX - yx;
                y2 = rightY - yy;
                z2 = rightZ - yz;
                x3 = rightX + yx;
                y3 = rightY + yy;
                z3 = rightZ + yz;
                PUT_QUAD(vertex, color);
                vertex += 6;
                p++;
            }
        } while (p != last);
        block->count = last - ((OrientedFlash *)block->data + block->first);
    }
    return vertex - out;
}

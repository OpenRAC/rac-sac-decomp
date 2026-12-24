/* FLASH_RegisterSystem__FUi -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the simple flashes. The second function ages
 * the attached flashes of a group, removes the dead ones and writes one screen sprite for
 * each one that is on screen.
 * Returns the index of the registered system.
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

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct AttachedFlash {
    float life;                             /* 0x00 */
    const VEC3 *pos;                        /* 0x04 */
    const FLASH_EmitterConfig *config;      /* 0x08 */
    int field_0C;                           /* 0x0C */
} AttachedFlash;

typedef struct SpriteCorner {
    unsigned int material;                  /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z, pad;                     /* 0x08 */
} SpriteCorner;

typedef struct SpriteContext {
    const Camera *camera;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
} SpriteContext;

extern float fabsf(float x);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material,
    int (*update)(void *out, int limit, const PAR_Group *group, const void *context),
    int size, int first, int second, void (*callback)(PAR_Group *group));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern void PAR_Translate__H1Z14FLASH_Particle_P9PAR_GroupPC4VEC3_v(PAR_Group *group, const VEC3 *offset);

extern int D_L01_00170D48(void *out, int limit, const PAR_Group *group, const void *context);
int D_L01_00171170(SpriteCorner *out, int limit, const PAR_Group *group, const SpriteContext *context);

int FLASH_RegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, D_L01_00170D48, 0x14, 0, -1, 0);
    system.translate = PAR_Translate__H1Z14FLASH_Particle_P9PAR_GroupPC4VEC3_v;
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ int ClampInt(int value, int low, int high)
{
    value = value < high ? value : high;
    value = value >= low ? value : low;
    return value;
}

int D_L01_00171170(SpriteCorner *out, int limit, const PAR_Group *group, const SpriteContext *context)
{
    PAR_Group *block;
    SpriteCorner *corner = out;
    SpriteCorner *end = out + limit;
    const Camera *camera = context->camera;
    unsigned int material = context->material;
    float centerX = camera->centerX;
    float centerY = camera->centerY;
    float centerZ = camera->centerZ;
    float limitX = camera->limitX;
    float limitY = camera->limitY;
    float scaleX = camera->scaleX;
    float scaleY = camera->scaleY;
    float m00 = camera->m[0][0];
    float m01 = camera->m[0][1];
    float m02 = camera->m[0][2];
    float m03 = camera->m[0][3];
    float m10 = camera->m[1][0];
    float m11 = camera->m[1][1];
    float m12 = camera->m[1][2];
    float m13 = camera->m[1][3];
    float m20 = camera->m[2][0];
    float m21 = camera->m[2][1];
    float m22 = camera->m[2][2];
    float m23 = camera->m[2][3];
    float m30 = camera->m[3][0];
    float m31 = camera->m[3][1];
    float m32 = camera->m[3][2];
    float m33 = camera->m[3][3];

    for (block = group->next; block != group; block = block->next) {
        AttachedFlash *p;
        AttachedFlash *last;
        int room = end - corner;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0) {
                continue;
            }
        }
        p = (AttachedFlash *)block->data + block->first;
        last = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FLASH_EmitterConfig *config = p->config;
                const VEC3 *pos = p->pos;
                float viewX, viewY, viewZ, x, y, z, w, inv;
                float size, half, halfX, halfY, offsetX, offsetY, screenX, screenY, dx, dy;
                float level, red, green, blue, alpha;
                int left, top, right, bottom, viewDepth, depth;
                unsigned int color;

                p->life = life - config->rate;
                size = config->size + config->sizeRange * life;
                viewX = pos->x;
                viewY = pos->y;
                viewZ = pos->z;
                do {
                    x = viewX * m00 + viewY * m10 + viewZ * m20 + m30;
                    y = viewX * m01 + viewY * m11 + viewZ * m21 + m31;
                    z = viewX * m02 + viewY * m12 + viewZ * m22 + m32;
                    w = viewX * m03 + viewY * m13 + viewZ * m23 + m33;
                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    offsetX = x * inv;
                    offsetY = y * inv;
                    half = size * inv;
                    halfX = scaleX * half;
                    halfY = scaleY * half;
                    dx = fabsf(offsetX) - halfX;
                    dy = fabsf(offsetY) - halfY;
                    screenX = centerX + offsetX;
                    screenY = centerY + offsetY;
                    left = screenX - halfX;
                    top = screenY - halfY;
                    right = screenX + halfX;
                    bottom = screenY + halfY;
                    viewDepth = centerZ + z * inv;
                    if (limitX < dx || limitY < dy) {
                        goto next;
                    }
                } while (0);
                depth = ClampInt(viewDepth + config->depthOffset, 0, 0xFFFF);
                level = MinFloat(config->fadeScale * life, 1.0f);
                red = config->red + config->redRange * level;
                green = config->green + config->greenRange * level;
                blue = config->blue + config->blueRange * level;
                alpha = config->alphaRange * level;
                color = (int)alpha << 24;
                color |= (int)blue << 16;
                color |= (int)green << 8;
                color |= (int)red;
                /* Two opposite corners; only the second one names the material. */
                do {
                    SpriteCorner *first = corner;
                    SpriteCorner *second = corner + 1;

                    do {
                        first->material = 0;
                    } while (0);
                    first->x = left;
                    first->y = top;
                    first->z = depth;
                    first->color = color;
                    do {
                        second->material = material;
                    } while (0);
                    do {
                        second->color = color;
                        second->x = right;
                        second->y = bottom;
                        second->z = depth;
                    } while (0);
                } while (0);
                corner += 2;
            next:
                p++;
            }
        } while (p != last);
        block->count = last - ((AttachedFlash *)block->data + block->first);
    }
    return corner - out;
}

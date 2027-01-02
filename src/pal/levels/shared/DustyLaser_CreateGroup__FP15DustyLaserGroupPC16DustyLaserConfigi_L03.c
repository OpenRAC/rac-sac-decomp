/* DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi -- 1212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates the particle group of a dusty laser and records its config. The
 * second function ages the dust sprites of a group: they fall, bounce on their
 * floor height and fade out, and each visible one becomes a screen sprite of two
 * vertices. Dead sprites are replaced by the last one.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef struct DustyLaserConfig DustyLaserConfig;

typedef struct DustyLaserGroup {
    ParBlock block;                         /* 0x00 */
    const DustyLaserConfig *config;         /* 0x14 */
    unsigned char flag18;                   /* 0x18 */
    unsigned char flag19;                   /* 0x19 */
} DustyLaserGroup;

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

typedef struct TesselateContext {
    const Camera *camera;                   /* 0x00 */
    unsigned int textureSize;               /* 0x04 */
} TesselateContext;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);

typedef struct SpriteVert {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x;                                /* 0x08 */
    short y;                                /* 0x0A */
    short z;                                /* 0x0C */
    short pad_0E;
} SpriteVert;

typedef struct DustSprite {
    float age;                              /* 0x00 */
    float fadeRate;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float floorY;                           /* 0x28 */
} DustSprite;

void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(DustyLaserGroup *self,
    const DustyLaserConfig *config, int count)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(self, count, 0);
    self->config = config;
    self->flag18 = 0;
    self->flag19 = 0;
}

/* Writes the top left vertex of a screen sprite, at the texture origin. */
#define PUT_TOP_LEFT(out, tint, px, py, pz) \
    do { \
        SpriteVert *vert = (out); \
 \
        vert->uv = 0; \
        vert->x = (px); \
        vert->y = (py); \
        vert->z = (pz); \
        vert->color = (tint); \
    } while (0)

/* Writes the bottom right vertex of a screen sprite. */
#define PUT_BOTTOM_RIGHT(out, texel, tint, px, py, pz) \
    do { \
        SpriteVert *vert = (out); \
 \
        vert->uv = (texel); \
        vert->color = (tint); \
        vert->x = (px); \
        vert->y = (py); \
        vert->z = (pz); \
    } while (0)

/* Projects a sprite and, when it is in front of the camera and touches the
 * screen, writes its two vertices. */
#define PUT_SPRITE(x, y, z, size, tint, alpha) \
    do { \
        float viewX = (x) * m00 + (y) * m10 + (z) * m20 + m30; \
        float viewY = (x) * m01 + (y) * m11 + (z) * m21 + m31; \
        float viewZ = (x) * m02 + (y) * m12 + (z) * m22 + m32; \
        float w = (x) * m03 + (y) * m13 + (z) * m23 + m33; \
 \
        if (!(w < 0.1f)) { \
            float inverse = 1.0f / w; \
            float scale = (size) * inverse; \
            float px = viewX * inverse; \
            float py = viewY * inverse; \
            float pz = viewZ * inverse; \
            float halfWidth = scaleX * scale; \
            float halfHeight = scaleY * scale; \
            float screenX = centerX + px; \
            float screenY = centerY + py; \
            float screenZ = centerZ + pz; \
            float overX = __builtin_fabsf(px) - halfWidth; \
            float overY = __builtin_fabsf(py) - halfHeight; \
            int left = screenX - halfWidth; \
            int top = screenY - halfHeight; \
            int depth = screenZ; \
            int right = screenX + halfWidth; \
            int bottom = screenY + halfHeight; \
 \
            if (!(overX > limitX) && !(overY > limitY)) { \
                unsigned int color = (tint) | ((int)((alpha) * 255.9f) << 24); \
 \
                PUT_TOP_LEFT(&out[0], color, left, top, depth); \
                PUT_BOTTOM_RIGHT(&out[1], textureSize, color, right, bottom, depth); \
                out += 2; \
            } \
        } \
    } while (0)

int func_L03_16BEE0(SpriteVert *verts, int maxVerts, ParBlock *group, const TesselateContext *context)
{
    SpriteVert *out = verts;
    SpriteVert *end = verts + maxVerts;
    const Camera *camera = context->camera;
    unsigned int textureSize = context->textureSize;
    ParBlock *block;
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
        DustSprite *first;
        DustSprite *last;
        DustSprite *p;

        if (end - out < block->count * 2) {
            block->count = (end - out) / 2;
            if (block->count == 0) {
                continue;
            }
        }
        first = (DustSprite *)block->data + block->start;
        last = first + block->count;
        p = first;
        do {
            float age = p->age + 1.0f / 25.0f;
            float alpha = 1.0f - age * p->fadeRate;

            if (alpha < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--last;
                    continue;
                }
            } else {
                float vx = p->vel.x;
                float vy = p->vel.y - 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
                float vz = p->vel.z;
                float x = p->pos.x + vx;
                float y = p->pos.y + vy;
                float z = p->pos.z + vz;
                float floorY = p->floorY;
                float size;

                p->age = age;
                if (y < floorY) {
                    y = floorY + floorY - y;
                    vx *= 0.9f;
                    vz *= 0.9f;
                    vy *= -0.75f;
                    p->vel.x = vx;
                    p->vel.z = vz;
                }
                size = p->size;
                p->vel.y = vy;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                PUT_SPRITE(x, y, z, size, p->color, alpha);
            }
            p++;
        } while (p != last);
        block->count = last - first;
        block->start = first - (DustSprite *)block->data;
    }
    return out - verts;
}

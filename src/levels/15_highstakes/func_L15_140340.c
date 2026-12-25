/* func_L15_140340 -- 1996 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Three functions of a particle system of spinning cards: binding the textures
 * of its four materials, the comparison that sorts the cards from far to near,
 * and the update that ages, moves and bounces the particles and draws them.
 * The size of a particle is set to the base size and written again when the
 * extra size is added.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct CardMaterialConfig {
    int texture;                            /* 0x00 */
    unsigned int material;                  /* 0x04 */
} CardMaterialConfig;

typedef struct CardConfig {
    int field_00;
    CardMaterialConfig slot[4];             /* 0x04 */
} CardConfig;

typedef struct CardMaterials {
    unsigned int material[4];               /* 0x00 */
} CardMaterials;

typedef struct Card {
    float life;                             /* 0x00 */
    float lifeStep;                         /* 0x04 */
    float shrinkTime;                       /* 0x08 */
    float scale;                            /* 0x0C */
    float scaleStep;                        /* 0x10 */
    float fadeTime;                         /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    VEC3 vel;                               /* 0x24 */
    unsigned int color;                     /* 0x30 */
    float baseSize;                         /* 0x34 */
    float extraSize;                        /* 0x38 */
    float gravity;                          /* 0x3C */
    float spin;                             /* 0x40 */
    float cosine;                           /* 0x44 */
    float sine;                             /* 0x48 */
    float drag;                             /* 0x4C */
    float spinDrag;                         /* 0x50 */
    float minSpin;                          /* 0x54 */
    float floorY;                           /* 0x58 */
    float size;                             /* 0x5C */
} Card;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef struct Camera {
    char pad_00[0x60];
    VEC3 front;                             /* 0x60 */
    int pad_6C;
    VEC3 eye;                               /* 0x70 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} RenderContext;

typedef struct SortEntry {
    int depth;                              /* 0x00 */
    Card *card;                             /* 0x04 */
} SortEntry;

#define MAX_SORTED 512

/* Two texel coordinates packed in one word. */
#define PACK_UV(u, v) ((u) | ((v) << 16))
#define UV_U(uv) ((uv) & 0xFFFF)
#define UV_V(uv) (((uv) >> 16) & 0xFFFF)

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused,
    float u0, float u1, float v0, float v1);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int fptoui(float x);
extern void qsort(void *base, unsigned int count, unsigned int width, int (*comparator)(const void *, const void *));

static __inline__ int IsTextureSet(int texture)
{
    return texture != -1;
}

static __inline__ int GetTextureHandle(int texture)
{
    return IsTextureSet(texture) ? g_ParticleTextureHandles[texture] : 0;
}

static __inline__ unsigned int BindTexture(unsigned int material, int handle)
{
    return material != 0 ? DRAW_SetMaterialTexHandle__FUii(material, handle) : 0;
}

void func_L15_140340(CardMaterials *self, const CardConfig *config)
{
    int handle0 = GetTextureHandle(config->slot[0].texture);
    int handle1 = GetTextureHandle(config->slot[1].texture);
    int handle2 = GetTextureHandle(config->slot[2].texture);
    int handle3 = GetTextureHandle(config->slot[3].texture);

    self->material[0] = BindTexture(config->slot[0].material, handle0);
    self->material[1] = BindTexture(config->slot[1].material, handle1);
    self->material[2] = BindTexture(config->slot[2].material, handle2);
    self->material[3] = BindTexture(config->slot[3].material, handle3);
}

int D_L15_001404A8(const void *a, const void *b)
{
    return ((const SortEntry *)b)->depth - ((const SortEntry *)a)->depth;
}

static __inline__ void ScaleXZ(VEC3 *v, float scale)
{
    v->x *= scale;
    v->z *= scale;
}

static __inline__ void Translate(VEC3 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

void *func_L15_1404B8(void *data, int maxVertices, ParBlock *group, const RenderContext *context)
{
    SortEntry sorted[MAX_SORTED];
    SortEntry *out = sorted;
    SortEntry *limit = &sorted[MAX_SORTED];
    SortEntry *entry;
    SortEntry *end;
    int room = maxVertices / 6;
    float eyeX = context->camera->eye.x;
    float eyeY = context->camera->eye.y;
    float eyeZ = context->camera->eye.z;
    float frontX = context->camera->front.x;
    float frontY = context->camera->front.y;
    float frontZ = context->camera->front.z;
    ParBlock *block;
    unsigned int uv;
    int count;

    for (block = group->next; block != group; block = block->next) {
        Card *first;
        Card *last;
        Card *p;

        if (room < block->count) {
            block->count = room;
            if (block->count == 0) {
                continue;
            }
        }
        first = (Card *)block->data + block->start;
        last = first + block->count;
        p = first;
        do {
            float life = p->life;
            float x, y, z, spin, cosine, sine, depth, oldCos, oldSin;

            p->life = life - p->lifeStep;
            if (p->life <= 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--last;
                }
                continue;
            }
            p->size = p->baseSize;
            if (life >= p->shrinkTime) {
                p->size = p->extraSize + p->baseSize;
            } else if (p->scale > 0.0f) {
                p->size += p->extraSize * p->scale;
                p->scale -= p->scaleStep;
            }
            ScaleXZ(&p->vel, p->drag);
            p->vel.y -= p->gravity;
            Translate(&p->pos, p->vel.x, p->vel.y, p->vel.z);
            if (p->vel.y < 0.0f && p->pos.y < p->floorY + p->size) {
                p->pos.y = p->floorY + p->size;
                p->vel.y = 0.0f;
                p->gravity = 0.0f;
            }
            x = p->pos.x;
            y = p->pos.y;
            z = p->pos.z;
            p->spin *= p->spinDrag;
            if (fabsf(p->spin) < fabsf(p->minSpin)) {
                p->spin = p->minSpin;
            }
            spin = p->spin;
            cosine = cosf(spin);
            sine = sqrtf(1.0f - cosine * cosine);
            if (spin < 0.0f) {
                sine = -sine;
            }
            oldCos = p->cosine;
            oldSin = p->sine;
            p->cosine = cosine * oldCos - sine * oldSin;
            p->sine = cosine * oldSin + sine * oldCos;
            depth = (x - eyeX) * frontX + (y - eyeY) * frontY + (z - eyeZ) * frontZ;
            if (depth > 0.1f && out != limit) {
                out->card = p;
                out->depth = (int)(depth * 10000.0f);
                out++;
                room--;
            }
            p++;
        } while (p != last);
        block->count = last - first;
        block->start = first - (Card *)block->data;
    }

    count = out - sorted;
    qsort(sorted, count, sizeof(SortEntry), D_L15_001404A8);
    uv = PACK_UV(context->width, context->height);
    end = sorted + count;
    for (entry = sorted; entry != end; entry++) {
        Card *p = entry->card;
        float x = p->pos.x;
        float y = p->pos.y;
        float z = p->pos.z;
        float cosine = p->cosine;
        float sine = p->sine;
        float size = p->size;
        unsigned int color = p->color;
        unsigned int material;
        VEC3 pos;

        if (p->life < p->fadeTime) {
            unsigned int alpha = fptoui((float)((color >> 24) & 0xFF) * p->life / p->fadeTime);

            color = (color & 0xFFFFFF) | (alpha << 24);
        }
        pos.x = x;
        pos.y = y;
        pos.z = z;
        material = PAR_GetSystemMaterial__Fi(group->material);
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, material, size, size, color,
            cosine, sine, 0, 0.0f / context->width, (float)UV_U(uv) / context->width,
            0.0f / context->height, (float)UV_V(uv) / context->height);
    }
    return 0;
}

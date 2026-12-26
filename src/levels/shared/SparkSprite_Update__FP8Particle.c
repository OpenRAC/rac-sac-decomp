/* SparkSprite_Update__FP8Particle -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a spark sprite for a frame. The second function moves, fades and draws the fast sprites
 * of a group and drops the dead ones.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Particle;

typedef struct FastSprite {
    float life;                             /* 0x00 */
    float step;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float sizeRange;                        /* 0x28 */
    float gravity;                          /* 0x2C */
    float drag;                             /* 0x30 */
    float alphaScale;                       /* 0x34 */
    int unk_38[2];
} FastSprite;

typedef struct PAR_BlockNode {
    struct PAR_BlockNode *prev, *next;      /* 0x00 */
    FastSprite *data;                       /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_BlockNode;

typedef struct PAR_Group {
    PAR_BlockNode blocks;                   /* 0x00 */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

extern int SparkSprite_UpdateInternal__FP8Particle(struct Particle *particle);
extern void *PAR_GetSystemMaterial__Fi(int system);

extern void *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const void *context, const VEC3 *pos,
    void *material, float width, float height, unsigned int color, int flags, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return color | alpha << 24;
}

/* The smaller of two numbers. */
static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

int SparkSprite_Update__FP8Particle(struct Particle *particle)
{
    return SparkSprite_UpdateInternal__FP8Particle(particle);
}

static int func_L01_165458(void *vertices, int maxVertices, PAR_Group *group)
{
    PAR_BlockNode *node;

    for (node = group->blocks.next; node != &group->blocks; node = node->next) {
        FastSprite *first = node->data + node->first;
        FastSprite *last = first + node->count;
        FastSprite *p = first;

        do {
            float zero = 0.0f;
            float life = p->life;

            if (life < zero) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    last--;
                    *p = *last;
                }
            } else {
                VEC3 pos;
                float drag, velX, velY, velZ, x, y, z, size;
                unsigned int alpha, color;

                drag = p->drag;
                alpha = (int)Min(p->alphaScale * life, 255.9f);
                velX = drag * p->vel.x;
                velY = drag * p->vel.y - p->gravity;
                velZ = drag * p->vel.z;
                x = p->pos.x + velX;
                y = p->pos.y + velY;
                z = p->pos.z + velZ;
                p->life = life - p->step;
                p->vel.x = velX;
                p->vel.y = velY;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                p->vel.z = velZ;
                size = p->size + p->sizeRange * life;
                color = WithAlpha(p->color, alpha);
                SetVec3(&pos, x, y, z);
                p++;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos,
                    PAR_GetSystemMaterial__Fi(group->system), size, size, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            }
        } while (p != last);
        node->count = last - first;
        node->first = first - node->data;
    }
    return 0;
}

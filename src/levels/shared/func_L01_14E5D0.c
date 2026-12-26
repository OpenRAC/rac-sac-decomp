/* func_L01_14E5D0 -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update of the ink blobs of a group: ages the blobs of every block, drops the dead ones
 * and draws the others as cards, at a place that follows from the life they have left. A
 * block keeps only as many blobs as there is room for six vertices each, although the
 * function writes no vertices itself: it returns 0.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct InkBlobTrail {
    float life;                             /* 0x00 */
    float step;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    int unk_28[2];
} InkBlobTrail;

typedef struct PAR_BlockNode {
    struct PAR_BlockNode *prev, *next;      /* 0x00 */
    InkBlobTrail *data;                     /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_BlockNode;

typedef struct PAR_Group {
    PAR_BlockNode blocks;                   /* 0x00 */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct PAR_UpdateContext {
    int unk_00;
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateContext;

typedef struct DRAW_Vertex {
    int unk_00[4];
} DRAW_Vertex;

extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern struct DRAW_Card *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, int flags, float u0, float u1, float v0, float v1);

int func_L01_14E5D0(DRAW_Vertex *vertices, int maxVertices, PAR_Group *group, const PAR_UpdateContext *context)
{
    DRAW_Vertex *end = vertices + maxVertices;
    unsigned int width = context->width;
    unsigned int height = context->height;
    PAR_BlockNode *node;

    for (node = group->blocks.next; node != &group->blocks; node = node->next) {
        InkBlobTrail *first, *last, *p;

        if (end - vertices < node->count * 6) {
            node->count = (end - vertices) / 6;
            if (node->count == 0) {
                continue;
            }
        }
        first = node->data + node->first;
        last = first + node->count;
        p = first;
        do {
            float life = p->life - p->step;

            if (life <= 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    last--;
                    *p = *last;
                }
            } else {
                VEC3 pos;
                float size = p->size;
                float x, y, z;

                p->life = life;
                x = p->pos.x + life * p->vel.x;
                y = p->pos.y + life * p->vel.y;
                z = p->pos.z + life * p->vel.z;
                pos.x = x;
                pos.y = y;
                pos.z = z;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos,
                    PAR_GetSystemMaterial__Fi(group->system), size, size, p->color, 0, 0.0f / context->width,
                    (float)width / context->width, 0.0f / context->height, (float)height / context->height);
                p++;
            }
        } while (p != last);
        node->count = last - first;
        node->first = first - node->data;
    }
    return 0;
}

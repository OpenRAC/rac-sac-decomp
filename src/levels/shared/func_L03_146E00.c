/* func_L03_146E00 -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the two vertices of one segment of a trail strip. Segments without
 * width and the last segment collapse to a point; the others go to the shared
 * routine, which may also start or close the strip.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    int uv;                  /* 0x00: two 16-bit texture coordinates */
    unsigned int color;      /* 0x04 */
    VEC3 pos;                /* 0x08 */
} TrailVertex;

typedef struct {
    int segmentCount;        /* 0x00 */
    char pad_04[0x1C];
    int style;               /* 0x20 */
    int unk_24;              /* 0x24 */
    unsigned int color;      /* 0x28 */
} TrailConfig;

typedef struct {
    char pad_00[0x14];
    VEC3 *head;              /* 0x14 */
    VEC3 *tail;              /* 0x18 */
    char pad_1C[4];
    TrailConfig *config;     /* 0x20 */
    char pad_24[0xC];
    signed char mode;        /* 0x30 */
} Trail;

typedef struct {
    char pad_00[0x25];
    signed char index;       /* 0x25 */
} TrailSegment;

extern TrailVertex D_L03_003DEE90;
extern TrailVertex D_L03_003DEEA4;
extern int D_L03_00296D70;
extern void func_L03_1470A0(Trail *trail, TrailSegment *segment, TrailVertex *verts, int a3, int slot, void *t0, unsigned int color, int a7, unsigned char flag, TrailVertex *edge, int b, float width);

#define SET_VERTEX(v, coords, tint, where) \
    do { \
        TrailVertex *vert = (v); \
        vert->uv = (coords); \
        vert->color = (tint); \
        vert->pos.x = (where)->x; \
        vert->pos.y = (where)->y; \
        vert->pos.z = (where)->z; \
    } while (0)

static __inline__ int IsOdd(int i)
{
    return i & 1;
}

void func_L03_146E00(Trail *trail, TrailSegment *segment, TrailVertex *verts, int a3, void *t0, const float *width, const int *alpha, signed char first, int a7, unsigned char flag, unsigned char closeStart)
{
    TrailConfig *config = trail->config;
    unsigned int color = (config->color & 0xFFFFFF) | (*alpha << 24);
    VEC3 *head = trail->head;
    VEC3 *tail = trail->tail;
    int base = first - 2;
    int slot = segment->index * 2 - base;

    if (*width == 0.0f) {
        SET_VERTEX(&verts[0], 0x40008000, color, head);
        SET_VERTEX(&verts[1], 0x40008000, color, head);
        SET_VERTEX(&D_L03_003DEE90, 0x80008000, color, head);
    } else if (segment->index == config->segmentCount - 1) {
        int odd = IsOdd(segment->index);

        SET_VERTEX(&verts[slot], odd ? 0x40008000 : 0x40000000, color, tail);
        SET_VERTEX(&verts[slot + 1], IsOdd(segment->index) ? 0x40008000 : 0x40000000, color, tail);
        SET_VERTEX(&D_L03_003DEEA4, IsOdd(segment->index) ? 0x80008000 : 0x80000000, color, tail);
        D_L03_00296D70 = segment->index;
    } else {
        TrailVertex *edge = 0;

        if (trail->mode == 2) {
            if (config->unk_24 == 1 && segment->index == 0) {
                if (closeStart) {
                    slot = 0;
                    edge = &D_L03_003DEE90;
                }
            } else if (slot == 2) {
                edge = &D_L03_003DEE90;
            } else if (segment->index >= D_L03_00296D70) {
                D_L03_00296D70 = segment->index;
                edge = &D_L03_003DEEA4;
            }
        } else if (slot == 2 && config->style == 3) {
            edge = &D_L03_003DEE90;
        } else if (segment->index >= D_L03_00296D70) {
            D_L03_00296D70 = segment->index;
            edge = &D_L03_003DEEA4;
        }
        func_L03_1470A0(trail, segment, verts, a3, slot, t0, color, a7, flag, edge, 1, *width);
    }
}

/* func_L03_146B50 -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the vertices of one beam segment: the closing pair at the start or the
 * end point of the beam, and the segment body in between.
 *
 * The retail code writes the uv of the second vertex of each closing pair twice,
 * first with the top bit and then without it, and it tests again whether the
 * segment is the first one; both redundancies are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BeamDef {
    unsigned int segmentCount; /* 0x00 */
    char pad_04[0x20];
    int order;          /* 0x24 */
    unsigned int color; /* 0x28 */
    float endRange;     /* 0x2C */
    float startRange;   /* 0x30 */
    float minHold;      /* 0x34 */
    float maxHold;      /* 0x38 */
    float minRate;      /* 0x3C */
    float maxRate;      /* 0x40 */
} BeamDef;

typedef struct Beam {
    char pad_00[0x14];
    VEC3 *start; /* 0x14 */
    VEC3 *end;   /* 0x18 */
    char pad_1C[4];
    BeamDef *def;    /* 0x20 */
    char pad_24[4];
    float offset[2]; /* 0x28 */
    signed char mode; /* 0x30 */
    signed char visibleCount; /* 0x31 */
    unsigned char firstVertex; /* 0x32 */
    signed char head; /* 0x33 */
    char pad_34[2];
    signed char firstSegment; /* 0x36 */
} Beam;

typedef struct BeamSegment {
    char pad_00[8];
    float time;       /* 0x08 */
    float from[2];    /* 0x0C */
    float to[2];      /* 0x14 */
    float blend;      /* 0x1C */
    float blendRate;  /* 0x20 */
    unsigned char state; /* 0x24 */
    signed char index;   /* 0x25 */
    unsigned char nextState; /* 0x26 */
    signed char moving;  /* 0x27 */
} BeamSegment;

typedef struct BeamVertex {
    unsigned int uv;    /* 0x00 */
    unsigned int color; /* 0x04 */
    VEC3 pos;           /* 0x08 */
} BeamVertex;

extern BeamVertex D_L03_003DEE74;
extern BeamVertex D_L03_003DEE90;
extern BeamVertex D_L03_003DEEA4;

extern void func_L03_1470A0(Beam *self, BeamSegment *segment, BeamVertex *verts, int arg3, int vertex, int arg5,
                            unsigned int color, float *offset, float width, int closed, BeamVertex *last, int first);

#define PUT_VERTEX(v, tex, col, p)   \
    do {                             \
        BeamVertex *vertex_ = (v);   \
        vertex_->uv = (tex);         \
        vertex_->color = (col);      \
        vertex_->pos.x = (p)->x;     \
        vertex_->pos.y = (p)->y;     \
        vertex_->pos.z = (p)->z;     \
    } while (0)

void func_L03_146B50(Beam *self, BeamSegment *segment, BeamVertex *verts, int arg3, int arg4, unsigned char joined,
                     float *startWidth, float *width, int *alpha, float *offset)
{
    BeamDef *def = self->def;
    unsigned int color = (def->color & 0xFFFFFF) | (*alpha << 24);
    int closed = 0;
    int next;
    int index;

    if (!joined) {
        int vertex;

        closed = self->mode == 2;
        vertex = segment->index * 2;
        next = vertex + 2;
        if (vertex == 0) {
            VEC3 *start = self->start;
            unsigned int u = 0x8000;

            PUT_VERTEX(&verts[0], u | 0x80000000, color, start);
            PUT_VERTEX(&verts[1], u | 0x80000000, color, start);
            verts[1].uv = u;
            PUT_VERTEX(&D_L03_003DEE90, u | 0x80000000, color, start);
        }
    } else {
        int vertex = (segment->index - self->firstSegment) * 2;

        verts += self->firstVertex + 4;
        next = vertex + 2;
        if (vertex == 0) {
            int first = 1;

            if (segment->index == self->firstSegment && self->mode == 2) {
                first = 0;
            }
            func_L03_1470A0(self, segment, verts, arg3, 0, arg4, color, self->offset, *startWidth,
                            first, &D_L03_003DEE74, 1);
            offset = 0;
        }
    }

    index = segment->index;
    if (index == def->segmentCount - 1) {
        VEC3 *end = self->end;
        unsigned int u = (index & 1) << 15;

        PUT_VERTEX(&verts[next], u | 0x80000000, color, end);
        PUT_VERTEX(&verts[next + 1], u | 0x80000000, color, end);
        verts[next + 1].uv = u;
        PUT_VERTEX(&D_L03_003DEEA4, u | 0x80000000, color, end);
    } else {
        func_L03_1470A0(self, segment, verts, arg3, next, arg4, color, offset, *width, closed, 0, 0);
    }
}

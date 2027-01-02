/* Electric_RegisterSystem__FUi -- 4096 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Registers the particle system of the electric beams. Its update function moves
 * the segments of a beam, drops the finished ones and writes the triangle strip
 * of the others; it returns the number of vertices written, 0 when the beam is
 * over or does not fit in the buffer.
 *
 * Kept from the original: at the start of a beam, a segment in phase 1 has its
 * width chosen by the drawing mode although both choices are 0.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Electric_Vertex {
    int uv;                     /* 0x00 */
    unsigned int color;         /* 0x04 */
    VEC3 pos;                   /* 0x08 */
} Electric_Vertex;

typedef struct Electric_Config {
    unsigned int segmentCount;  /* 0x00 */
    char pad_04[4];
    float sideOffset;           /* 0x08 */
    float forwardOffset;        /* 0x0C */
    char pad_10[4];
    float delay;                /* 0x14 */
    float startTime;            /* 0x18 */
    float endTime;              /* 0x1C */
    int startMode;              /* 0x20 */
    int endMode;                /* 0x24 */
    char pad_28[3];
    unsigned char alpha;        /* 0x2B */
} Electric_Config;

typedef struct Electric_Segment {
    float span[2];              /* 0x00 */
    float time;                 /* 0x08 */
    VEC2 from;                  /* 0x0C */
    VEC2 to;                    /* 0x14 */
    float blend;                /* 0x1C */
    float rate;                 /* 0x20 */
    unsigned char phase;        /* 0x24 */
    signed char index;          /* 0x25 */
    unsigned char nextPhase;    /* 0x26 */
    signed char drifting;       /* 0x27 */
} Electric_Segment;

typedef struct PAR_Group {
    struct PAR_Group *previous; /* 0x00 */
    struct PAR_Group *next;     /* 0x04 */
    void *data;                 /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
    unsigned short system;      /* 0x10 */
    unsigned char kind;         /* 0x12 */
    const VEC3 *start;          /* 0x14 */
    const VEC3 *end;            /* 0x18 */
    const VEC3 *side;           /* 0x1C */
    Electric_Config *config;    /* 0x20 */
    float timer;                /* 0x24 */
    VEC2 offset;                /* 0x28 */
    signed char state;          /* 0x30 */
    unsigned char step;         /* 0x31 */
    unsigned char emitted;      /* 0x32 */
    unsigned char removed;      /* 0x33 */
    signed char kindOfStrip;    /* 0x34 */
    char pad_35;
    signed char upper;          /* 0x36 */
    signed char lower;          /* 0x37 */
} PAR_Group;

typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct PAR_System {
    int words[8];               /* 0x00 */
} PAR_System;

typedef int (*PAR_UpdateFn)(void *vertices, int maxVertices, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

/* The highest segment number that func_L03_146E00 has recorded in this update; func_L03_146B50, which writes
 * the segments of a strip whose kind is not 1, does not use it.
 * It is declared as the member of a structure because the retail code clears it before it loads the ends of
 * the beam, an order that the compiler does not keep for a plain int. */
typedef struct Electric_Last {
    int index;                  /* 0x00 */
} Electric_Last;

extern Electric_Last D_L03_00296D70;
extern Electric_Vertex D_L03_003DEE60[2];
extern Electric_Vertex *D_L03_003DEE88;
extern Electric_Vertex D_L03_003DEE90[2];
extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateFn update, int particleSize, int field_0A, int priority,
    void (*groupCallback)(PAR_Group *group));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern int func_L03_1464F0(PAR_Group *beam, Electric_Segment *segment, float dt);
extern void func_L03_146A58(PAR_Group *beam, Electric_Segment *segment, float *startWidth, float *endWidth, int *alpha);

extern void func_L03_146B50(PAR_Group *beam, Electric_Segment *segment, Electric_Vertex *verts, const VEC3 *center, const VEC3 *up,
                     unsigned char joined, float *startWidth, float *width, int *alpha, VEC2 *offset);

extern void func_L03_146E00(PAR_Group *beam, Electric_Segment *segment, Electric_Vertex *verts, const VEC3 *center, const VEC3 *up,
                     const float *width, const int *alpha, signed char first, VEC2 *offset, unsigned char flag, unsigned char closeStart);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Gives v unit length; false when it is too short for that. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-7f)
        return 0;
    scale = 1.0f / sqrtf(square);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void NormalizeUp(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void GetSpan(const float *span, float *start, float *end)
{
    *start = span[0];
    *end = span[1];
}

static __inline__ unsigned char IsOdd(unsigned char value)
{
    return value & 1;
}

static __inline__ unsigned char IsAt(const Electric_Segment *segment, int index)
{
    return segment->index == index;
}

static __inline__ float OffsetX(Electric_Segment *segment)
{
    if (segment->drifting > 0) {
        return (segment->to.x - segment->from.x) * segment->blend + segment->from.x;
    }
    return segment->from.x;
}

static __inline__ float OffsetY(Electric_Segment *segment)
{
    if (segment->drifting > 0) {
        return (segment->to.y - segment->from.y) * segment->blend + segment->from.y;
    }
    return segment->from.y;
}

static __inline__ Electric_Segment *BlockBegin(PAR_Group *block)
{
    return (Electric_Segment *)block->data + block->first;
}

static __inline__ Electric_Segment *BlockEnd(PAR_Group *block)
{
    return BlockBegin(block) + block->count;
}

static int func_L03_145100(void *buffer, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

int Electric_RegisterSystem__FUi(unsigned int material)
{
    PAR_System system;

    /* The update function changes the group that its type declares constant. */
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0), 6),
        (PAR_UpdateFn)func_L03_145100, sizeof(Electric_Segment), 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}

static int func_L03_145100(void *buffer, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
/* Writes one vertex of the strip. */
#define COPY_VERTEX(i, in) \
    do { \
        Electric_Vertex *vertex_ = &vertices[i]; \
        const Electric_Vertex *source_ = (in); \
        vertex_->uv = source_->uv; \
        vertex_->color = source_->color; \
        vertex_->pos.x = source_->pos.x; \
        vertex_->pos.y = source_->pos.y; \
        vertex_->pos.z = source_->pos.z; \
    } while (0)

    Electric_Vertex *vertices = buffer;
    Electric_Config *config = group->config;
    PAR_Group *block;
    VEC3 center;
    VEC3 direction;
    VEC3 up;
    VEC2 offset;
    float step;
    signed char first;
    signed char joined;
    signed char head;
    int mode;
    int vertexCount;
    const Electric_Vertex *source;

    D_L03_00296D70.index = 0;
    Subtract(&center, group->end, group->start);
    AddScaled(&center, group->start, &center, config->forwardOffset);
    AddScaled(&center, &center, group->side, config->sideOffset);
    Subtract(&direction, group->end, group->start);
    if (!Normalize(&direction))
        return 0;
    Cross(&up, &direction, group->side);
    NormalizeUp(&up);

    memset(&offset, 0, sizeof(offset));
    first = 0;
    joined = 0;
    step = 0.0f;
    head = -1;
    mode = -1;
    if (group->state == 0) {
        step = 1.0f / (config->startTime * 25.0f);
        mode = config->startMode;
    } else if (group->state == 2) {
        step = 1.0f / (config->endTime * 25.0f);
        mode = config->endMode;
    } else if (group->state == 1) {
        if (config->delay >= 0.0f)
            step = 1.0f / (config->delay * 25.0f);
    }

    if (mode == 2) {
        step *= 0.5f;
        if (group->state == 2) {
            first = config->segmentCount - group->emitted;
            joined = 1;
            head = config->segmentCount - group->removed - 2;
        } else {
            head = group->emitted * 0.5f - 2.0f;
        }
    } else if (mode == 3) {
        unsigned int half = config->segmentCount * 0.5f;
        unsigned int done;

        joined = 1;
        step *= 0.5f;
        done = group->emitted * 0.5f;
        first = config->segmentCount - group->emitted;
        if (group->state == 2) {
            head = half - group->removed - 2;
        } else {
            head = half + done - 2;
        }
    } else if (mode == 1) {
        if (group->state == 2) {
            joined = 1;
            first = (config->segmentCount - group->emitted) * 2;
        } else {
            head = group->emitted - 2;
        }
    }

    if (group->kindOfStrip == 1)
        vertexCount = group->emitted * 2 + 6;
    else
        vertexCount = group->emitted * 2 + 10;
    vertices += 2;
    for (block = group->next; block != group; block = block->next) {
        Electric_Segment *begin;
        Electric_Segment *end;
        Electric_Segment *segment;

        if (vertexCount >= maxVertices) {
            block->count = 0;
            continue;
        }
        begin = BlockBegin(block);
        end = BlockEnd(block);
        segment = begin;
        do {
            if (IsAt(segment, head)) {
                offset.x = OffsetX(segment);
                offset.y = OffsetY(segment);
            }
            if (func_L03_1464F0(group, segment, step)) {
                if (--group->emitted == 0) {
                    block->count = 0;
                    group->state = 3;
                    return 0;
                }
                if (joined)
                    first += 2;
                if (mode == 3) {
                    if (segment->index <= group->lower) {
                        unsigned int half;

                        group->removed++;
                        half = config->segmentCount * 0.5f;
                        group->upper = group->removed + half;
                        group->lower = half - group->removed - 1;
                        offset.x = OffsetX(segment);
                        offset.y = OffsetY(segment);
                        head = -1;
                    } else {
                        group->offset.x = OffsetX(segment);
                        group->offset.y = OffsetY(segment);
                    }
                } else if (mode == 2) {
                    if (segment->index < config->segmentCount * 0.5f) {
                        if (joined)
                            first -= 2;
                        group->removed++;
                        group->offset.x = OffsetX(segment);
                        group->offset.y = OffsetY(segment);
                    }
                } else {
                    group->removed++;
                }
                vertexCount -= 2;
                if (segment == begin) {
                    begin++;
                    segment++;
                } else {
                    end--;
                    *segment = *end;
                }
            } else {
                segment++;
            }
        } while (segment != end);

        if (group->kindOfStrip == 2)
            D_L03_003DEE88 = &vertices[group->emitted + 1];
        else
            D_L03_003DEE88 = 0;

        segment = begin;
        do {
            float startWidth, endWidth;
            int alpha;

            GetSpan(segment->span, &startWidth, &endWidth);
            alpha = config->alpha;

            func_L03_146A58(group, segment, &startWidth, &endWidth, &alpha);
            if (group->kindOfStrip == 1) {
                float width = endWidth;
                VEC2 *edge = 0;
                unsigned char closed = 0;

                if (IsAt(segment, 0)) {
                    if (segment->phase == 3)
                        width = startWidth;
                    else if (segment->phase == 1 && mode == 3)
                        width = 0.0f;
                    else
                        width = 0.0f;
                    func_L03_146E00(group, segment, vertices, &center, &up, &width, &alpha, first, 0, 0, 1);
                    width = endWidth;
                } else if (mode == 3) {
                    int half = (unsigned int)(config->segmentCount * 0.5f);

                    if (segment->index < half) {
                        if (segment->index == (config->segmentCount - group->emitted) * 0.5f)
                            func_L03_146E00(group, segment, vertices - 2, &center, &up, &startWidth, &alpha, first, &group->offset, 1, 0);
                    } else {
                        edge = &offset;
                    }
                } else if (mode == 1) {
                    if (group->state == 2) {
                        if (segment->index == config->segmentCount - group->emitted)
                            func_L03_146E00(group, segment, vertices - 2, &center, &up, &startWidth, &alpha, first, &group->offset, 0, 0);
                    } else {
                        edge = &offset;
                    }
                } else if (mode == 2) {
                    if (group->state == 2) {
                        if (segment->index == (config->segmentCount - group->emitted) * 0.5f) {
                            func_L03_146E00(group, segment, vertices - 2, &center, &up, &startWidth, &alpha, first, &group->offset, 0, 0);
                        } else if (segment->phase == 4) {
                            edge = &offset;
                            closed = 1;
                        }
                    }
                }
                func_L03_146E00(group, segment, vertices, &center, &up, &width, &alpha, first, edge, closed, 0);
            } else {
                VEC2 *edge = 0;
                int index = segment->index;
                unsigned char second = index > group->lower;

                if (group->state == 2) {
                    if (!second)
                        edge = index == head + 1 ? &offset : 0;
                } else {
                    edge = &offset;
                }
                func_L03_146B50(group, segment, vertices, &center, &up, second, &startWidth, &endWidth, &alpha, edge);
            }
            segment++;
        } while (segment != end);
        block->count = end - begin;
        block->first = begin - (Electric_Segment *)block->data;
    }

    if (group->kindOfStrip == 2) {
        signed char next = group->emitted + 2;

        if (IsOdd(group->emitted)) {
            vertices[next] = vertices[next - 1];
            vertices[next + 1] = vertices[next + 2];
        } else {
            const Electric_Vertex *source = D_L03_003DEE60;

            COPY_VERTEX(next, source);
            source = &D_L03_003DEE60[1];
            COPY_VERTEX(next + 1, source);
        }
    }
    vertices -= 2;
    if (vertexCount >= maxVertices)
        return 0;
    source = D_L03_003DEE90;
    COPY_VERTEX(0, source);
    COPY_VERTEX(1, source);
    source++;
    COPY_VERTEX(vertexCount - 2, source);
    COPY_VERTEX(vertexCount - 1, source);
    return vertexCount;
}

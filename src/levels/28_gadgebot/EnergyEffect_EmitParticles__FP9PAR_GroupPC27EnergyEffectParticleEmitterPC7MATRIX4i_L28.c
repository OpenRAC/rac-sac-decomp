/* EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i -- 2344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the particles of an energy effect: each one starts at a random place of a ring behind the origin of the
 * matrix, rushes toward it while its size changes, and lives for a random number of frames. The second function
 * moves the streaks of the system for a frame, and builds the cards that show them.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct DRAW_RenderContext {
    char pad_00[0x70];
    VEC3 eye;                               /* 0x70 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* What the particles of an energy effect are made from. */
typedef struct EnergyEffectParticleEmitter {
    float radius;                           /* 0x00 */
    float distance;                         /* 0x04 */
    int framesMin;                          /* 0x08 */
    int framesMax;                          /* 0x0C */
    float acceleration;                     /* 0x10 */
    float spinMin;                          /* 0x14 */
    float spinMax;                          /* 0x18 */
    unsigned int startColor;                /* 0x1C */
    unsigned int endColor;                  /* 0x20 */
    float startWidthMin;                    /* 0x24 */
    float startWidthMax;                    /* 0x28 */
    float startHeightMin;                   /* 0x2C */
    float startHeightMax;                   /* 0x30 */
    float endWidthMin;                      /* 0x34 */
    float endWidthMax;                      /* 0x38 */
    float endHeightMin;                     /* 0x3C */
    float endHeightMax;                     /* 0x40 */
} EnergyEffectParticleEmitter;

typedef struct EnergyEffectParticle {
    const struct MATRIX4 *matrix;           /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    float directionX;                       /* 0x10 */
    float directionY;                       /* 0x14 */
    float life;                             /* 0x18 */
    float decay;                            /* 0x1C */
    float speed;                            /* 0x20 */
    float acceleration;                     /* 0x24 */
    float width;                            /* 0x28 */
    float widthStep;                        /* 0x2C */
    float height;                           /* 0x30 */
    float heightStep;                       /* 0x34 */
    float sinSpin;                          /* 0x38 */
    float cosSpin;                          /* 0x3C */
    unsigned int startColor;                /* 0x40 */
    unsigned int endColor;                  /* 0x44 */
    float blend;                            /* 0x48 */
    float blendStep;                        /* 0x4C */
} EnergyEffectParticle;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern EnergyEffectParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

/* A random number below the limit, or zero when there is no range. */
static __inline__ int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

/* Points v along the angle in the XY plane. */
static __inline__ void SetDirection(VEC3 *v, float angle)
{
    v->x = cosf(angle);
    v->y = sinf(angle);
}

/* Scales the XY part of v. */
static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

void EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i(PAR_Group *group, const EnergyEffectParticleEmitter *emitter, const struct MATRIX4 *matrix, int wanted)
{
    float speed = sqrtf(emitter->distance / emitter->acceleration);

    while (wanted > 0) {
        int count;
        EnergyEffectParticle *first = PAR_Emit__FPiP9PAR_Groupi(&count, group, wanted);
        EnergyEffectParticle *end;
        EnergyEffectParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            float frames = RandomInt(emitter->framesMin, emitter->framesMax);
            float decay = 1.0f / frames;
            float startSize, endSize, angle;

            p->speed = -speed;
            p->acceleration = emitter->acceleration;
            p->life = 1.0f;
            p->decay = decay;
            startSize = RandomRange(emitter->startWidthMin, emitter->startWidthMax);
            endSize = RandomRange(emitter->endWidthMin, emitter->endWidthMax);
            p->width = startSize;
            p->widthStep = (endSize - startSize) * decay;
            startSize = RandomRange(emitter->startHeightMin, emitter->startHeightMax);
            endSize = RandomRange(emitter->endHeightMin, emitter->endHeightMax);
            p->height = startSize;
            p->heightStep = (endSize - startSize) * decay;
            p->blend = 0.0f;
            p->blendStep = decay;
            p->startColor = emitter->startColor;
            p->endColor = emitter->endColor;
            angle = RandomUnit() * 2.0f * 3.14159265f;
            SetDirection(&p->pos, angle);
            Scale(&p->pos, emitter->radius);
            p->pos.z = -emitter->distance;
            p->directionX = p->pos.x;
            p->directionY = p->pos.y;
            angle = RandomRange(emitter->spinMin, emitter->spinMax);
            p->cosSpin = cosf(angle);
            p->sinSpin = sinf(angle);
            p->matrix = matrix;
        }
        wanted -= count;
    }
}

/* The group of the streaks, which share one opacity. */
typedef struct StreakGroup {
    PAR_Group group;                        /* 0x00 */
    int alpha;                              /* 0x14 */
} StreakGroup;

/* A streak that runs from one point to another. */
typedef struct StreakParticle {
    VEC3 from;                              /* 0x00 */
    VEC3 to;                                /* 0x0C */
    float unk_18;
    float along;                            /* 0x1C */
    float speed;                            /* 0x20 */
    float length;                           /* 0x24 */
    float unk_28;
    float width;                            /* 0x2C */
    unsigned int color;                     /* 0x30 */
} StreakParticle;

typedef struct StreakVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} StreakVertex;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

/* Writes one vertex of the strip; the texture coordinates are packed, v above u. */
#define PUT_VERTEX(vertex, st, rgba, px, py, pz) \
    do { \
        StreakVertex *vertex_ = (vertex); \
\
        vertex_->uv = (st); \
        vertex_->color = (rgba); \
        vertex_->pos.x = (px); \
        vertex_->pos.y = (py); \
        vertex_->pos.z = (pz); \
    } while (0)

/* Writes the card of one streak: two joined triangles, with the first and the last vertex repeated so that the
 * cards of a strip stay apart. Jumps to skip when the streak points at the camera. */
#define PUT_CARD(vertices, from, to, direction, halfWidth, rgba, skip) \
    do { \
        float shortest = 9.5367431640625e-7f; \
        float fromX = (from).x; \
        float fromY = (from).y; \
        float fromZ = (from).z; \
        float toX = (to).x; \
        float toY = (to).y; \
        float toZ = (to).z; \
        float fromEyeX = fromX - eyeX; \
        float fromEyeY = fromY - eyeY; \
        float fromEyeZ = fromZ - eyeZ; \
        float fromSideX = fromEyeY * (direction).z - fromEyeZ * (direction).y; \
        float fromSideY = fromEyeZ * (direction).x - fromEyeX * (direction).z; \
        float fromSideZ = fromEyeX * (direction).y - fromEyeY * (direction).x; \
        float fromSquare = fromSideX * fromSideX + fromSideY * fromSideY + fromSideZ * fromSideZ; \
        float toEyeX, toEyeY, toEyeZ, toSideX, toSideY, toSideZ, toSquare; \
        float fromScale, fromOffsetX, fromOffsetY, fromOffsetZ, toScale, toOffsetX, toOffsetY, toOffsetZ; \
        float fromLeftX, fromLeftY, fromLeftZ, fromRightX, fromRightY, fromRightZ; \
        float toLeftX, toLeftY, toLeftZ, toRightX, toRightY, toRightZ; \
\
        if (fromSquare < shortest) \
            goto skip; \
        toEyeX = toX - eyeX; \
        toEyeY = toY - eyeY; \
        toEyeZ = toZ - eyeZ; \
        toSideX = toEyeY * (direction).z - toEyeZ * (direction).y; \
        toSideY = toEyeZ * (direction).x - toEyeX * (direction).z; \
        toSideZ = toEyeX * (direction).y - toEyeY * (direction).x; \
        toSquare = toSideX * toSideX + toSideY * toSideY + toSideZ * toSideZ; \
        if (toSquare < shortest) \
            goto skip; \
        fromScale = (halfWidth) * (1.0f / sqrtf(fromSquare)); \
        fromOffsetX = fromSideX * fromScale; \
        fromOffsetY = fromSideY * fromScale; \
        fromOffsetZ = fromSideZ * fromScale; \
        toScale = (halfWidth) * (1.0f / sqrtf(toSquare)); \
        toOffsetX = toSideX * toScale; \
        toOffsetY = toSideY * toScale; \
        toOffsetZ = toSideZ * toScale; \
        fromLeftX = fromX - fromOffsetX; \
        fromLeftY = fromY - fromOffsetY; \
        fromLeftZ = fromZ - fromOffsetZ; \
        fromRightX = fromX + fromOffsetX; \
        fromRightY = fromY + fromOffsetY; \
        fromRightZ = fromZ + fromOffsetZ; \
        toLeftX = toX - toOffsetX; \
        toLeftY = toY - toOffsetY; \
        toLeftZ = toZ - toOffsetZ; \
        toRightX = toX + toOffsetX; \
        toRightY = toY + toOffsetY; \
        toRightZ = toZ + toOffsetZ; \
        PUT_VERTEX(&(vertices)[0], uvStartLeft, rgba, fromLeftX, fromLeftY, fromLeftZ); \
        PUT_VERTEX(&(vertices)[1], uvStartLeft, rgba, fromLeftX, fromLeftY, fromLeftZ); \
        PUT_VERTEX(&(vertices)[2], 0, rgba, fromRightX, fromRightY, fromRightZ); \
        PUT_VERTEX(&(vertices)[3], uvStopLeft, rgba, toLeftX, toLeftY, toLeftZ); \
        PUT_VERTEX(&(vertices)[4], uvStopRight, rgba, toRightX, toRightY, toRightZ); \
        PUT_VERTEX(&(vertices)[5], uvStopRight, rgba, toRightX, toRightY, toRightZ); \
    } while (0)

/* Moves the streaks for a frame, and builds the strip of cards that face the camera. */
static int func_L28_0F63B8(StreakVertex *vertices, int maxVertices, const StreakGroup *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    StreakVertex *out = vertices;
    StreakVertex *last = vertices + maxVertices;
    float eyeX = render->eye.x;
    float eyeY = render->eye.y;
    float eyeZ = render->eye.z;
    /* The packed texture coordinates of three corners of a card; the fourth one has none. */
    unsigned int uvStartLeft = 0x80000000;
    unsigned int uvStopRight = 0x8000;
    unsigned int uvStopLeft = 0x80008000;
    PAR_Group *node;

    for (node = group->group.next; node != &group->group; node = node->next) {
        unsigned int room = last - out;
        StreakParticle *p;
        StreakParticle *end;

        if (room < node->count * 6u) {
            node->count = room / 6u;
            if (node->count == 0)
                continue;
        }
        p = (StreakParticle *)node->data + node->first;
        end = p + node->count;
        do {
            VEC3 direction, start, stop;
            unsigned int color;
            float along, tail, head, width;

            p->along += p->speed;
            if (1.0f <= p->along) {
                end--;
                *p = *end;
                continue;
            }
            color = (p->color & 0xFFFFFF) | (group->alpha << 24);
            Subtract(&direction, &p->from, &p->to);
            along = p->along;
            tail = along;
            if (tail < 0.0f)
                tail = 0.0f;
            head = along + p->length;
            if (head > 1.0f)
                head = 1.0f;
            Lerp(&start, &p->from, &p->to, tail);
            Lerp(&stop, &p->from, &p->to, head);
            width = p->width;

            PUT_CARD(out, start, stop, direction, width, color, next);
            out += 6;
        next:
            p++;
        } while (p != end);
        node->count = end - ((StreakParticle *)node->data + node->first);
    }
    return out - vertices;
}

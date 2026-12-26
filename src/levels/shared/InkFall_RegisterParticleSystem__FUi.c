/* InkFall_RegisterParticleSystem__FUi -- 1572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the vertex format and primitive type of the material, then creates the ink fall
 * particle system with it and registers the system. The second function belongs to the ink
 * drip system, which registers it: it moves, turns and draws the drops for a frame, and leaves
 * a decal where one ends on a surface. The vertex count of a card is a variable there, so the
 * division by it keeps its test for zero.
 * Returns the index of the system.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct DRAW_VertexUVColorPos {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    float depth;                            /* 0x0C */
} DRAW_VertexUVColorPos;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct PAR_System {
    int words[8];
} PAR_System;

typedef struct DECAL_CSRampEmitter {
    const void *config;                     /* 0x00 */
    const void *ring;                       /* 0x04 */
    const VEC3 *center;                     /* 0x08 */
    const VEC3 *axisX;                      /* 0x0C */
    const VEC3 *axisY;                      /* 0x10 */
    const void *parent;                     /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct InkDripConfig {
    char pad_00[0x10];
    float gravity;                          /* 0x10 */
    char pad_14[0x18];
    const void *decal;                      /* 0x2C */
} InkDripConfig;

typedef struct InkDripParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    VEC2 heading;                           /* 0x20 */
    VEC2 turn;                              /* 0x28 */
    float lifetime;                         /* 0x30 */
    float time;                             /* 0x34 */
    VEC3 normal;                            /* 0x38: x is 2 when nothing is hit */
    const InkDripConfig *config;            /* 0x44 */
} InkDripParticle;

typedef int PAR_UpdateAndTesselateFunc(DRAW_VertexUVColorPos *vertices, int vertexCount, PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);

extern int D_L01_0026D0D0[4];
extern char D_L01_0026D0E0[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern int func_L01_14E5D0(DRAW_VertexUVColorPos *vertices, int vertexCount, PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
    PAR_System *system, unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int second,
    void (*finish)(PAR_Group *));
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *hint);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int wanted, float age, float step);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float v0, float u1, float v1);

int InkFall_RegisterParticleSystem__FUi(unsigned int material)
{
    PAR_System system;

    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, material, func_L01_14E5D0, 0x30, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Where a drop is after a time, on its parabola. */
static __inline__ void GetPosition(VEC3 *out, const InkDripParticle *p, float gravity, float time)
{
    out->x = p->pos.x + p->velocity.x * time;
    out->y = p->pos.y + p->velocity.y * time + gravity * 0.5f * (time * time);
    out->z = p->pos.z + p->velocity.z * time;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

/* Turns the heading of a drop by its angle for a frame. */
static __inline__ void Turn(InkDripParticle *p)
{
    float headingX = p->heading.x;
    float headingY = p->heading.y;
    float sine = p->turn.y;
    float cosine = p->turn.x;
    float x = cosine * headingX - sine * headingY;
    float y = cosine * headingY + sine * headingX;

    p->heading.x = x;
    p->heading.y = y;
}

int func_L01_14E940(DRAW_VertexUVColorPos *vertices, int vertexCount, PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    DRAW_VertexUVColorPos *vertexEnd = vertices + vertexCount;
    unsigned int width = context->width;
    unsigned int height = context->height;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        InkDripParticle *first, *end, *p;
        int room = vertexEnd - vertices;
        int vertexesPerCard = 6;

        /* Drop the particles that the vertex buffer has no room for. */
        if (room < node->count * vertexesPerCard) {
            node->count = room / vertexesPerCard;
            if (node->count == 0)
                continue;
        }
        first = (InkDripParticle *)node->data + node->first;
        end = first + node->count;
        p = first;
        do {
            float time = p->time + 1.0f;
            const InkDripConfig *config = p->config;
            float gravity = config->gravity;
            VEC3 pos;

            if (time >= p->lifetime) {
                if (p->normal.x != 2.0f && config->decal != 0) {
                    VEC3 up;
                    VEC3 left;
                    VEC3 center;
                    VEC3 direction;
                    DECAL_CSRampEmitter emitter;

                    GetPosition(&pos, p, gravity, time);
                    emitter.config = config->decal;
                    AddScaled(&center, &pos, &p->normal, 0.05f);
                    RandomDirection(&direction);
                    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&up, &left, &p->normal, &direction);
                    emitter.center = &center;
                    emitter.axisY = &up;
                    emitter.axisX = &left;
                    emitter.parent = 0;
                    emitter.ring = D_L01_0026D0E0;
                    EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L01_0026D0D0[1], &emitter, 1, 0.0f, 0.0f);
                }
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                float x = p->pos.x + p->velocity.x * time;
                float y = p->pos.y + p->velocity.y * time + gravity * 0.5f * (time * time);
                float z = p->pos.z + p->velocity.z * time;
                float size = p->size;

                p->time = time;
                Turn(p);
                pos.x = x;
                pos.y = y;
                pos.z = z;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, p->color, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
                p++;
            }
        } while (p != end);
        node->count = end - first;
        node->first = first - (InkDripParticle *)node->data;
    }
    return 0;
}

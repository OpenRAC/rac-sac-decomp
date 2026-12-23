/* Level01DogDoor_Update__FP4Mobyf -- 1988 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animates the electric field of the dog door: picks new random texture
 * offsets and scales when the current blend ends and, while the door is not
 * switched off, draws the field as three stacked strips.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Blend {
    float from;
    float to;
} Blend;

typedef struct ElectricLayer {
    Blend offsetU; /* 0x00 */
    Blend offsetV; /* 0x08 */
    Blend scale[4]; /* 0x10 */
} ElectricLayer;

typedef struct DogDoorState {
    ElectricLayer layers[2]; /* 0x00 */
    float time;              /* 0x60 */
    float duration;          /* 0x64 */
} DogDoorState;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 forward;        /* 0x10 */
    VEC4 up;             /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[0x18];
    DogDoorState *state; /* 0x58 */
    char pad_5C[0x14];
    float offTime;       /* 0x70 */
} Moby;

typedef struct Vertex {
    float u, v;         /* 0x00 */
    unsigned int color; /* 0x08 */
    float x, y, z;      /* 0x0C */
} Vertex;

extern unsigned int g_dogdoor_electricMat1;

extern int rand(void);
extern float sqrtf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

#define RAND_SCALE (1.0f / 2147483648.0f)

#define PUT_VERTEX(vert, tu, tv, col, p) \
    do {                                 \
        Vertex *out = (vert);            \
        out->u = (tu);                   \
        out->v = (tv);                   \
        out->color = (col);              \
        out->x = (p).x;                  \
        out->y = (p).y;                  \
        out->z = (p).z;                  \
    } while (0)

static __inline__ float RandomUnit(void)
{
    return (float)rand() * RAND_SCALE;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * RAND_SCALE * range + low;
}

static __inline__ float Evaluate(const Blend *blend, float t)
{
    return (blend->to - blend->from) * t + blend->from;
}

static __inline__ void CopyXyz(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *out, const VEC4 *v, float length)
{
    float current = Length(v);
    float scale = length / current;

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void Level01DogDoor_Update__FP4Mobyf(Moby *moby, float dt)
{
    DogDoorState *state = moby->state;
    float t;

    state->time += dt;
    t = state->time / state->duration;
    if (t >= 1.0f) {
        t = 0.0f;
        state->time = 0.0f;
        state->duration = RandomRange(0.3f, 0.5f);

        state->layers[0].offsetU.from = state->layers[0].offsetU.to;
        state->layers[0].offsetV.from = state->layers[0].offsetV.to;
        state->layers[0].scale[0].from = state->layers[0].scale[0].to;
        state->layers[0].scale[1].from = state->layers[0].scale[1].to;
        state->layers[0].scale[2].from = state->layers[0].scale[2].to;
        state->layers[0].scale[3].from = state->layers[0].scale[3].to;
        state->layers[1].offsetU.from = state->layers[1].offsetU.to;
        state->layers[1].offsetV.from = state->layers[1].offsetV.to;
        state->layers[1].scale[0].from = state->layers[1].scale[0].to;
        state->layers[1].scale[1].from = state->layers[1].scale[1].to;
        state->layers[1].scale[2].from = state->layers[1].scale[2].to;
        state->layers[1].scale[3].from = state->layers[1].scale[3].to;

        state->layers[0].offsetU.to = RandomRange(0.0f, 0.0f);
        state->layers[0].offsetV.to = RandomRange(0.0f, 0.0f);
        state->layers[0].scale[0].to = RandomRange(0.5f, 10.0f);
        state->layers[0].scale[1].to = RandomRange(0.5f, 10.0f);
        state->layers[0].scale[2].to = RandomRange(0.5f, 10.0f);
        state->layers[0].scale[3].to = RandomRange(0.5f, 10.0f);
        state->layers[1].offsetU.to = RandomRange(0.0f, 0.0f);
        state->layers[1].offsetV.to = RandomRange(0.0f, 0.0f);
        state->layers[1].scale[0].to = RandomRange(0.5f, 10.0f);
        state->layers[1].scale[1].to = RandomRange(0.5f, 10.0f);
        state->layers[1].scale[2].to = RandomRange(0.5f, 10.0f);
        state->layers[1].scale[3].to = RandomRange(0.5f, 10.0f);
    }

    moby->offTime -= dt;
    if (moby->offTime < 0.0f) {
        moby->offTime = 0.0f;
    }

    if (!(moby->offTime > 0.0f)) {
        float offsetU = Evaluate(&state->layers[0].offsetU, t);
        float offsetV = Evaluate(&state->layers[0].offsetV, t);
        unsigned int color = COLOR_Lerp__FUiUif(0xCCCCCCCC, 0x66666666, RandomUnit());
        float right = Evaluate(&state->layers[0].scale[0], t);
        float left = Evaluate(&state->layers[0].scale[1], t);
        float u1 = right + 0.0f + offsetU;
        float u0 = 1.0f - left + offsetU;
        float v0 = offsetV + 0.0f;
        float v1 = offsetV + 1.0f;
        VEC3 center;
        VEC3 across;
        VEC3 along;
        Vertex *verts;
        int i;

        CopyXyz(&center, &moby->pos);
        AddScaled(&center, &moby->up, 0.4f);
        AddScaled(&center, &moby->forward, 0.4f);
        SetLength(&across, &moby->forward, 0.5f);
        SetLength(&along, &moby->right, 0.6f);

        verts = DRAW_GetVertexBuffer__Fv();
        {
            VEC3 a, b, c, d;

            a.x = center.x + across.x;
            a.y = center.y + across.y;
            a.z = center.z + across.z;
            b.x = center.x - across.x;
            b.y = center.y - across.y;
            b.z = center.z - across.z;
            a.x += along.x * 0.4f;
            a.y += along.y * 0.4f;
            a.z += along.z * 0.4f;
            b.x += along.x * 0.4f;
            b.y += along.y * 0.4f;
            b.z += along.z * 0.4f;
            c.x = a.x - along.x * 0.15f;
            c.y = a.y - along.y * 0.15f;
            c.z = a.z - along.z * 0.15f;
            d.x = b.x - along.x * 0.15f;
            d.y = b.y - along.y * 0.15f;
            d.z = b.z - along.z * 0.15f;

            if (DRAW_GetVertexBufferSpace__Fv() >= 3 * 6 * sizeof(Vertex)) {
                for (i = 0; i < 3; i++) {
                    PUT_VERTEX(&verts[0], u0, v0, color, a);
                    PUT_VERTEX(&verts[1], u0, v0, color, a);
                    PUT_VERTEX(&verts[2], u1, v0, color, b);
                    PUT_VERTEX(&verts[3], u0, v1, color, c);
                    PUT_VERTEX(&verts[4], u1, v1, color, d);
                    PUT_VERTEX(&verts[5], u1, v1, color, d);
                    verts += 6;
                    DRAW_PushMesh__FiUii(6, g_dogdoor_electricMat1, 0);

                    a.x -= along.x * 0.333f;
                    a.y -= along.y * 0.333f;
                    a.z -= along.z * 0.333f;
                    b.x -= along.x * 0.333f;
                    b.y -= along.y * 0.333f;
                    b.z -= along.z * 0.333f;
                    c.x -= along.x * 0.333f;
                    c.y -= along.y * 0.333f;
                    c.z -= along.z * 0.333f;
                    d.x -= along.x * 0.333f;
                    d.y -= along.y * 0.333f;
                    d.z -= along.z * 0.333f;
                }
            }
        }
    }
}

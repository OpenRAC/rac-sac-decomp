/* SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby -- 3420 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves and draws the vortex of the suck cannon: updates its seven rings and its dust, then joins
 * the rings into one spinning, scrolling funnel mesh and puts a turning glow on every ring but the
 * last. A vortex with its own configuration always stands upright and grows over its first 62
 * frames.
 *
 * Work without an effect that the retail code does: the up vector of the player is copied to the
 * stack and not read from there; every point of a ring is stored after its first half and again
 * when it is complete; the centre of each ring is kept as the position of the start, which only
 * the first loop reads; the terms of the easing curve and of the second texture row that are zero
 * are multiplied and added.
 */

struct VEC3 {
    float x;
    float y;
    float z;
};

struct Moby;

struct PLAYER {
    char pad_00[0x10];
    VEC3 up;                                /* 0x10 */
};

#define VORTEX_RINGS 7
#define VORTEX_SIDES 13

struct DRAW_Card;
struct TornadoConfig;

struct VortexRing {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float radius;                           /* 0x18 */
    float pulse;                            /* 0x1C */
    unsigned int color;                     /* 0x20 */
};                               /* 0x24 */

struct VortexData {
    Moby *moby;                             /* 0x00 */
    float spin;                             /* 0x04 */
    float scroll;                           /* 0x08 */
    const TornadoConfig *config;            /* 0x0C */
    int frames;                             /* 0x10 */
    unsigned char deferDraw;                /* 0x14 */
    char pad_15[3];
    VortexRing rings[VORTEX_RINGS];         /* 0x18 */
};

struct ScreenVert {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x;                                /* 0x08 */
    float y;                                /* 0x0C */
    float z;                                /* 0x10 */
};                               /* 0x14 */

#define PUT_VERT(v, texel, tint, px, py, pz) \
    do { \
        ScreenVert *out = (v); \
        out->uv = (texel); \
        out->color = (tint); \
        out->x = (px); \
        out->y = (py); \
        out->z = (pz); \
    } while (0)

extern "C" {
extern PLAYER *g_pActivePlayer;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern unsigned int g_suckCannonVortexMat;
extern unsigned int g_suckCannonCoronaMat;
extern const char D_L03_002D3A18[];               /* "SuckUpdate" */
extern const char D_L03_002D3A28[];               /* "SuckCannon" */
extern const char D_L03_002D3A38[];               /* "SuckDust" */
extern const char D_L03_002D3A48[];               /* "SuckDraw" */

extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
void PROFILER_EndBlock__FPCc(const char *name);
void func_L03_1513C0(VortexData *self, const VEC3 *start, const Moby *target);
void func_L03_1519A8(VortexData *self, const VEC3 *nozzle);
ScreenVert *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
DRAW_Card *DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color, float angle);
float cosf(float x);
float sqrtf(float x);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Upright(VEC3 *right, VEC3 *up)
{
    Set(up, 0.0f, 0.0f, -1.0f);
    Set(right, 1.0f, 0.0f, 0.0f);
}

static inline void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 9.53674316e-07f)) {
        float inverse;

        inverse = 1.0f / Sqrt(lengthSquared);
        Scale(v, v, inverse);
    }
}

static inline void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = LengthSquared(v);

    if (lengthSquared < 9.53674316e-07f) {
        Copy(v, fallback);
    } else {
        float inverse;

        inverse = 1.0f / Sqrt(lengthSquared);
        v->x = inverse * v->x;
        v->y = inverse * v->y;
        v->z = inverse * v->z;
    }
}

static inline void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

/* Brings a value that left the range by less than its length back into it. */
static inline void Wrap(float &value, const float &low, const float &high)
{
    if (value < low) {
        value = high - (low - value);
    } else if (value > high) {
        value = value - high + low;
    }
}

/* A smooth step from 0 to 1. The curve is a cubic with all four terms written out. */
static inline float Ease(const float &value)
{
    float t2 = value * value;

    return -2.0f * t2 * value + 3.0f * t2 + 0.0f * value + 0.0f;
}

extern "C" void SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(VortexData *self, const VEC3 *start, Moby *target)
{
    VEC3 points[VORTEX_SIDES];
    float cosines[VORTEX_SIDES];
    float sines[VORTEX_SIDES];
    VEC3 dir;
    VEC3 playerUp;
    VEC3 right;
    VEC3 up;
    VEC3 pos;
    PLAYER *player;
    ScreenVert *vert;

    if (self->config) {
        player = g_pActivePlayer;
        self->frames++;
    } else {
        player = MOBY_GetOwner__FPC4Moby(self->moby);
    }
    PROFILER_BeginBlock__FPCcUi(D_L03_002D3A18, 1);
    func_L03_1513C0(self, start, target);
    PROFILER_EndBlock__FPCc(D_L03_002D3A28);
    PROFILER_BeginBlock__FPCcUi(D_L03_002D3A38, 1);
    func_L03_1519A8(self, start);
    PROFILER_EndBlock__FPCc(D_L03_002D3A28);
    PROFILER_BeginBlock__FPCcUi(D_L03_002D3A48, 1);
    vert = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(VORTEX_RINGS * VORTEX_SIDES * 2, g_suckCannonVortexMat, 0);
    if (vert) {
        float scale;
        float angle;
        int vertsPerRing;

        scale = 1.0f;
        if (self->config && self->frames < 62) {
            scale = (float)self->frames / 62.0f;
        }
        float step = 0.523598790f;
        angle = -3.14159274f;
        vertsPerRing = VORTEX_SIDES * 2;
        Subtract(&dir, &self->rings[0].pos, start);
        NormalizeOr(&dir, &G_AtVector);
        if (self->config) {
            Upright(&right, &up);
        } else {
            Copy(&playerUp, &player->up);
            Cross(&right, &playerUp, &dir);
            Normalize(&right);
            Cross(&up, &dir, &right);
        }
        Copy(&pos, start);
        for (unsigned int i = 0; i < VORTEX_SIDES; i++) {
            SinCos(angle, &sines[i], &cosines[i]);
            AddScaled(&points[i], &pos, &right, cosines[i] * 0.06f);
            AddScaled(&points[i], &points[i], &up, sines[i] * 0.06f);
            angle += step;
        }
        for (unsigned int ring = 0; ring < VORTEX_RINGS; ring++) {
            VEC3 center;
            float width = self->rings[ring].radius * scale;
            float t = self->rings[ring].pulse;

            if (t < 0.5f) {
                t = t + t;
            } else {
                t = 1.0f - (t - 0.5f) * 2.0f;
            }
            width += width * Ease(t) * 0.35f;
            self->rings[ring].pulse += 0.05f;
            Wrap(self->rings[ring].pulse, 0.0f, 1.0f);
            Copy(&center, &self->rings[ring].pos);
            for (unsigned int j = 0; j < VORTEX_SIDES; j++) {
                VEC3 point;
                unsigned int u;
                unsigned int uv0;
                unsigned int uv1;
                unsigned int color0;
                unsigned int color1;
                float v;

                AddScaled(&point, &center, &right, cosines[j] * width);
                AddScaled(&point, &point, &up, sines[j] * width);
                u = (unsigned int)((float)(j * 0x8000) / 12.0f + self->spin * 32768.0f);
                v = self->scroll * 32768.0f;
                uv0 = u | ((unsigned int)(v + 32768.0f) << 16);
                uv1 = u | ((unsigned int)(v + 0.0f) << 16);
                color0 = self->rings[ring].color;
                color1 = color0;
                if (ring >= 3) {
                    color1 = self->rings[ring - 1].color;
                }
                PUT_VERT(&vert[j * 2], uv0, color0, points[j].x, points[j].y, points[j].z);
                PUT_VERT(&vert[j * 2 + 1], uv1, color1, point.x, point.y, point.z);
                Copy(&points[j], &point);
            }
            self->spin += 0.1f;
            Wrap(self->spin, 0.0f, 1.0f);
            Copy(&pos, &center);
            if (ring < VORTEX_RINGS - 1) {
                float size = width * 1.3f;
                float turn = -self->spin * 6.28318548f + (float)ring * 0.785398185f;
                unsigned int glow;

                Wrap(turn, -3.14159274f, 3.14159274f);
                glow = ((int)((float)((self->rings[ring].color >> 24) & 0xFF) * 0.4f) << 24) | 0xFFFFFF;
                DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&self->rings[ring].pos, &dir, g_suckCannonCoronaMat, size, size, glow, turn);
                Subtract(&dir, &self->rings[ring + 1].pos, &self->rings[ring].pos);
                Normalize(&dir);
                if (self->config) {
                    Upright(&right, &up);
                } else {
                    Cross(&right, &G_UpVector, &dir);
                }
                Normalize(&right);
                Cross(&up, &dir, &right);
            }
            vert += vertsPerRing;
        }
        self->spin += -0.04f;
        Wrap(self->spin, 0.0f, 1.0f);
        self->scroll += -0.2f;
        Wrap(self->scroll, 0.0f, 1.0f);
    }
    PROFILER_EndBlock__FPCc(D_L03_002D3A48);
}

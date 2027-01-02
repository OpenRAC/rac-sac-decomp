/* DanceSniper_Update__FP4Mobyf -- 1724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the sniper of the dance. While aiming, its laser dot wanders around
 * the active player between random points and the sniper turns towards it;
 * while firing, it shoots the laser at the dot at random intervals.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct DustyLaserGroup {
    char pad_00[0x1C];
} DustyLaserGroup;

typedef struct DanceSniperState {
    DustyLaserGroup laser;                  /* 0x00 */
    VEC3 muzzle;                            /* 0x1C */
    VEC3 dot;                               /* 0x28 */
    VEC3 start;                             /* 0x34 */
    VEC3 end;                               /* 0x40 */
    float rate;                             /* 0x4C */
    unsigned int sound;                     /* 0x50 */
} DanceSniperState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    DanceSniperState *state;                /* 0x58 */
    char pad_5C[0x14];
    float time;                             /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct FloatRange {
    float min, max;
} FloatRange;

/* Globals that are read again on every use. */
typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

typedef struct AimHeight {
    float value;
} AimHeight;

typedef struct TextureRef {
    int id;
} TextureRef;

extern PlayerRef g_pActivePlayer;
extern AimHeight D_L07_0025B15C;            /* set by DanceSniper_SetAimHeight */
extern TextureRef D_L07_0031210C;
extern FloatRange D_L07_002991A0;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *pos, int a2, int a3);
extern void DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(DustyLaserGroup *group, const VEC3 *from, const VEC3 *to);
extern void DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(const VEC3 *from, const VEC3 *to, int hit, Moby *owner);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int flags, float u0, float u1, float v0, float v1);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float f0, float f1, int flag, float f2, float f3, float f4);

/* Smooth step between two values. */
static __inline__ float EaseFloat(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void VEC_Ease(VEC3 *dst, const VEC3 *a, const VEC3 *b, float t)
{
    dst->x = EaseFloat(&a->x, &b->x, t);
    dst->y = EaseFloat(&a->y, &b->y, t);
    dst->z = EaseFloat(&a->z, &b->z, t);
}

static __inline__ void VEC_AddXZ(VEC3 *dst, const VEC4 *v)
{
    dst->x += v->x;
    dst->z += v->z;
}

static __inline__ void VEC_SubXZ(VEC4 *dst, const VEC4 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->z = a->z - b->z;
}

static __inline__ void VEC_NormalizeXZ(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367432e-07f)) {
        scale = 1.0f / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}

/* A random point of the unit sphere. */
static __inline__ void VEC_RandomUnit(VEC3 *v)
{
    float angle, cosine, sine, radius;

    v->z = rand() * (2.0f * 4.656613e-10f) - 1.0f;
    angle = rand() * (6.2831855f * 4.656613e-10f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    radius = sqrtf(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

void DanceSniper_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceSniperState *state = self->state;
    unsigned char mode = self->mode;

    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        VEC4 target;
        unsigned int material;

        if (self->phase == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(&state->laser, &state->muzzle, &state->dot);
            self->phase = 1;
        }
        self->time += state->rate;
        if (self->time > 1.0f) {
            self->time = 1.0f;
        }
        VEC_Ease(&state->dot, &state->start, &state->end, self->time);
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(g_pActivePlayer.player->moby, &target, 0, 0);
        VEC_AddXZ(&state->dot, &target);
        state->dot.y = D_L07_0025B15C.value;
        VEC_SubXZ(&self->forward, &target, &self->pos);
        VEC_NormalizeXZ(&self->forward);
        self->right.x = self->forward.z;
        self->right.z = -self->forward.x;
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, D_L07_0031210C.id, 0, 0, 1, 1, 0, 3, 0, 0);
        DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff(&state->dot, material, 0.1f, 0.1f, 0xFF0000FF, 0, 0.0f, 1.0f, 0.0f, 1.0f);
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_SetPosition__FUiPC4VEC3(state->sound, &state->dot);
        } else {
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x0222B12E, &state->dot,
                1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        if (self->time >= 1.0f) {
            self->time = 0.0f;
            VEC_CopyTo(&state->start, &state->end);
            VEC_RandomUnit(&state->end);
            VEC_Scale(&state->end, RandomRange(-0.25f, 0.25f));
            state->end.y = D_L07_0025B15C.value;
            state->rate = 1.0f / (RandomRange(0.5f, 1.0f) * 25.0f);
        }
    } else if (mode == 2) {
        self->time -= 1.0f / 25.0f;
        if (self->time <= 0.0f) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x71E1897D, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(&state->muzzle, &state->dot, self->phase != 0, 0);
            self->time = RandomRange(D_L07_002991A0.min, D_L07_002991A0.max);
        }
    }
}

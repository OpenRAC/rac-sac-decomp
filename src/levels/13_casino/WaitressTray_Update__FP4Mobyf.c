/* WaitressTray_Update__FP4Mobyf -- 1932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a waitress's tray.
 *
 * Standing still (mode 0), it keeps its drinks visible. While it is refilled (mode 1) a glow and a circle of sparks are drawn over it
 * for three seconds: the glow grows at the start and shrinks at the end, the old drinks are tinted, fade out and are destroyed, then
 * three new ones appear and fade in. Mode 6 turns the tray until the next drink stands in front. In mode 7 it flies as a ball: the
 * simulation moves it, or its spin dies out once it rests, and it makes one sound when it lands.
 *
 * The surface information filled by the simulation is not read. The retail code also ends the last phase of the refill inside the loop
 * over the drinks, once for each of them.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    u32 word_00;
    u32 word_04;
} SOUND_ASSET_HANDLE;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long pad_A0 : 41;         /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long rest : 15;
} ApeObj;

typedef struct BALLPHYSICS_Body {
    u8 flags;                               /* 0x00, 4 = resting */
    char pad_01[0xF];
    VEC3 axis;                              /* 0x10 */
    float sine;                             /* 0x1C */
    float cosine;                           /* 0x20 */
    char pad_24[0x14];
    u8 landed;                              /* 0x38 */
} BALLPHYSICS_Body;

typedef struct BALLPHYSICS_Config {
    float field_00;                         /* 0x00 */
    float spinDamping;                      /* 0x04 */
} BALLPHYSICS_Config;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

struct TrayState;

typedef struct Moby {
    union {
        MATRIX4 matrix;                     /* 0x00 */
        struct {
            VEC4 row[3];
            VEC3 pos;                       /* 0x30 */
        } place;
    } m;
    char pad_40[5];
    u8 mode;                                /* 0x45 */
    u8 phase;                               /* 0x46 */
    char pad_47[5];
    ApeObj *object;                         /* 0x4C */
    char pad_50[8];
    struct TrayState *state;                /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[4];
    union {
        u32 word;                           /* 0x6C */
        u8 channel[4];
    } color;
    float timer;                            /* 0x70 */
} Moby;

typedef struct TrayState {
    Moby *drinks[4];                        /* 0x00 */
    u8 field_10;                            /* 0x10 */
    u8 next;                                /* 0x11 */
    float angle;                            /* 0x14 */
    float glowHeight;                       /* 0x18 */
    float glowWidth;                        /* 0x1C */
    BALLPHYSICS_Body body;                  /* 0x20 */
} TrayState;

struct BALLPHYSICS_Dispatcher;
extern struct BALLPHYSICS_Dispatcher g_WaitressTray_physics;
extern const BALLPHYSICS_Config D_L13_0025FA20;
extern const float D_L13_0025FA78[4];
extern int D_L13_0025FAB8;
extern char D_L13_0029FA40[];
extern unsigned int D_L13_003A4508;
extern SOUND_ASSET_HANDLE D_L13_003A1C38;
extern float sqrtf(float x);
extern float fabsf(float x);

extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *position, unsigned int material, float width, float height,
    unsigned int color, int a, float angle, int b);

extern void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int system, const VEC3 *pos, const void *params,
    float step, float angle);

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void WaitressTray_DrinkSpawn__FP4Mobyi(Moby *moby, int index);

extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float radius, float gravity);

extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);

extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *in, int op,
    float x, float y, float z, float sine, float cosine);

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
    float pitch, int follow, float distance, unsigned char channel, int loop);

/* Brings the rotation of each step closer to none. */
static __inline__ void DampSpin(float *stepCosine, float *stepSine, float amount)
{
    float cosine = *stepCosine * amount + (1.0f - amount);
    float sine = *stepSine * amount;
    float length = sqrtf(cosine * cosine + sine * sine);
    float scale = 1.0f / length;

    *stepCosine = cosine * scale;
    *stepSine = sine * scale;
}

static __inline__ void Simulate(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
    CollSurfaceInfo *surface, const BALLPHYSICS_Config *config, float radius, float gravity)
{
    if (body->flags & 4) {
        DampSpin(&body->cosine, &body->sine, config->spinDamping);
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, surface, config, radius, gravity);
    }
}

static __inline__ void RotateAxis(MATRIX3 *rotation, const VEC3 *axis, float sine, float cosine)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(rotation, rotation, 0, axis->x, axis->y, axis->z, sine, cosine);
}

static __inline__ void SimulateTray(Moby *moby, TrayState *state)
{
    CollSurfaceInfo surface;

    Simulate(&state->body, &g_WaitressTray_physics, &moby->m.place.pos, &surface, &D_L13_0025FA20, 0.2f, 10000.0f);
}

static __inline__ void Turn(Moby *moby, const BALLPHYSICS_Body *body)
{
    MATRIX3 rotation;

    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &moby->m.matrix);
    RotateAxis(&rotation, &body->axis, body->sine, body->cosine);
    VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&moby->m.matrix, &rotation);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void DrawGlow(const Moby *moby, const TrayState *state)
{
    VEC3 pos;

    Copy(&pos, &moby->m.place.pos);
    pos.y += 0.1f;
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&pos, D_L13_003A4508, state->glowWidth, state->glowHeight, 0xD0D57B10, 0, 0.3f, 0);
}

static __inline__ void SetAlpha(ApeObj *object, unsigned char alpha)
{
    object->alpha = alpha;
}

static __inline__ void SetOpacity(ApeObj *object, float opacity)
{
    object->alpha = (int)(opacity * 255.0f);
}

/* Brings a value back between two limits. */
static __inline__ float WrapRange(float *value, float min, float max)
{
    float a = *value;

    if (a < min) {
        a = *value = max - (min - a);
    } else if (a > max) {
        a = *value = (a - max) + min;
    }
    return a;
}

/* The result of an inline test, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float range)
{
    Bool result;

    result.value = fabsf(a - b) <= range;
    return result;
}

void WaitressTray_Update__FP4Mobyf(Moby *moby, float dt)
{
    TrayState *state = moby->state;

    switch (moby->mode) {
    case 1:
        moby->timer -= dt;
        if (moby->timer <= 0.0f) {
            moby->mode = 0;
            break;
        }
        if (moby->timer > 2.75f) {
            state->glowHeight += 0.071f;
            state->glowWidth += 0.071f;
        } else if (moby->timer < 0.2f) {
            state->glowHeight -= 0.071f;
            state->glowWidth -= 0.071f;
        }
        DrawGlow(moby, state);
        SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L13_0025FAB8, &moby->m.place.pos, D_L13_0029FA40, 0.0f, 0.0f);
        switch (moby->phase) {
        case 2:
            if (moby->timer <= 2.75f) {
                int i;

                for (i = 0; i < 4; i++) {
                    Moby *drink = state->drinks[i];

                    if (drink != 0) {
                        drink->flags |= 0x40;
                        drink->color.word = 0xD0D57B10;
                        SetAlpha(drink->object, 0xD0);
                    }
                }
                moby->phase = 3;
            }
            /* fall through */
        case 3: {
            int i;

            for (i = 0; i < 4; i++) {
                Moby *drink = state->drinks[i];

                if (drink != 0) {
                    if (drink->color.word < 0x07000000) {
                        drink->color.word = 0x00D57B10;
                    } else {
                        drink->color.word -= 0x07000000;
                    }
                    SetOpacity(drink->object, (float)drink->color.channel[3] / 255.0f);
                }
            }
            if (moby->timer <= 1.75f) {
                int i;

                for (i = 0; i < 4; i++) {
                    if (state->drinks[i] != 0) {
                        MOBY_DestroyMoby__FP4MobybN21(state->drinks[i], 1, 1, 1);
                        state->drinks[i] = 0;
                    }
                }
                moby->phase = 4;
                state->angle = 0.0f;
            }
            break;
        }
        case 4:
            if (moby->timer <= 1.25f) {
                int i;

                for (i = 1; i < 4; i++) {
                    Moby *drink;

                    WaitressTray_DrinkSpawn__FP4Mobyi(moby, i);
                    drink = state->drinks[i];
                    drink->flags |= 0x40;
                    drink->color.word = 0x00D57B10;
                    SetAlpha(drink->object, 0);
                }
                moby->phase = 5;
            }
            break;
        case 5: {
            int i;

            for (i = 1; i < 4; i++) {
                Moby *drink = state->drinks[i];

                if (drink->color.word > 0xD0D57B10) {
                    drink->color.word = 0xD0D57B10;
                } else {
                    drink->color.word += 0x07000000;
                }
                SetOpacity(drink->object, (float)drink->color.channel[3] / 255.0f);
            }
            if (moby->timer <= 0.25f) {
                int i;

                for (i = 1; i < 4; i++) {
                    state->drinks[i]->flags &= ~0x40;
                    moby->phase = 0;
                }
            }
            break;
        }
        }
        break;
    case 6:
        if (IsNear(state->angle, D_L13_0025FA78[state->next], 0.05235988f).value) {
            state->angle = D_L13_0025FA78[state->next];
            moby->mode = 0;
        } else {
            state->angle += 0.05235988f;
            WrapRange(&state->angle, 0.0f, 6.2831853f);
        }
        break;
    case 7:
        SimulateTray(moby, state);
        Turn(moby, &state->body);
        moby->timer += dt;
        if (!state->body.landed && (state->body.flags & 0x20)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L13_003A1C38, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->body.landed = 1;
        }
        break;
    case 0: {
        int i;

        for (i = 0; i < 4; i++) {
            Moby *drink = state->drinks[i];

            if (drink != 0) {
                drink->color.word = 0xFFFFFFFF;
                drink->flags |= 0x40;
            }
        }
        break;
    }
    }
}

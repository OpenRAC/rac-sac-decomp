/* TitaniumBolt_Update__FP4Mobyf -- 1520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow of a titanium bolt while its container is open, starts the
 * pickup scene when the player comes close and finishes it with the animation.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Glow {
    float angle; /* 0x00 */
    float angleSpeed; /* 0x04 */
    float pulse; /* 0x08 */
    float pulseSpeed; /* 0x0C */
    float size; /* 0x10 */
    float sizeRange; /* 0x14 */
    char pad_18[0x4];
} Glow;

typedef struct TitaniumBoltState {
    Glow glows[2]; /* 0x00 */
    char pad_38[0x4];
    VEC3 playerPos; /* 0x3C */
} TitaniumBoltState;

struct Tie;

typedef struct TitaniumBoltParams {
    float cameraC; /* 0x00 */
    float cameraD; /* 0x04 */
    float cameraE; /* 0x08 */
    float cameraB; /* 0x0C */
    float cameraA; /* 0x10 */
    char pad_14[0x4];
    const struct Tie *container; /* 0x18 */
} TitaniumBoltParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    TitaniumBoltParams *params; /* 0x54 */
    TitaniumBoltState *state; /* 0x58 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x44];
    int mode; /* 0x44 */
} GadgetState;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
    char pad_264[0x158];
    int anim; /* 0x3BC */
    char pad_3C0[0x1B4];
    GadgetState *gadgets; /* 0x574 */
    char pad_578[0x53C];
    StateMachine states; /* 0xAB4 */
    State unk_CB8; /* 0xCB8 */
    char pad_CBC[0x534];
    int flags; /* 0x11F0 */
} PLAYER;

/* The holder of the active player. */
typedef struct ActivePlayer {
    PLAYER *player; /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern int G_levelId;
extern int g_ParticleTextureHandles[];
extern const unsigned int D_L01_002AE578[];
extern float D_L01_0026CB88;
extern MATRIX4 D_L01_003B29D0;

extern float sqrtf(float x);
extern float sinf(float x);
extern int TIE_IsBreakableDestroyed__FPC3Tie(const struct Tie *tie);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int flag);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void PLAYER_SetUserCam__Fb(int on);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void LevelMusic_Fade__FUib(unsigned int channel, int stop);
extern void CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(MATRIX4 *out, const VEC3 *target, float a, float b, float c, float d, float e);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void TitaniumBolt_Finish__FP4Moby(Moby *moby);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f) {
        angle -= 6.28318548f;
    } else if (angle < -3.14159274f) {
        angle += 6.28318548f;
    }
    return angle;
}

/* Turns and pulses one layer of the glow and draws it. */
static __inline__ void DrawGlow(Glow *glow, const VEC3 *pos, const unsigned int *colors, unsigned int layer)
{
    unsigned int color;
    unsigned int material;
    float size;

    glow->angle = WrapAngle(glow->angle + glow->angleSpeed);
    glow->pulse = WrapAngle(glow->pulse + glow->pulseSpeed);
    color = colors[layer];
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[288], 0, 1, 1, 1, 0, 3, 10, 0);
    size = glow->size + glow->sizeRange * sinf(glow->pulse);
    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, material, size, size, color, glow->angle, 0);
}

static __inline__ void SnapAnim(Moby *moby, unsigned int anim)
{
    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, 0.0f);
}

static __inline__ void DrawGlows(Glow *glows, const VEC3 *pos, const unsigned int *colors)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        DrawGlow(&glows[i], pos, colors, i);
    }
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ int IsInMode(const GadgetState *gadgets, int mode)
{
    return gadgets->mode == mode;
}

void TitaniumBolt_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    TitaniumBoltParams *params = self->params;
    TitaniumBoltState *state = self->state;
    PLAYER *player;

    if (!IsInMode(g_pActivePlayer.player->gadgets, 1)) {
        return;
    }
    if (GetCameraMatrix() == 0) {
        return;
    }
    if (params->container != 0 && !TIE_IsBreakableDestroyed__FPC3Tie(params->container)) {
        return;
    }
    player = g_pActivePlayer.player;
    switch (self->mode) {
    case 0: {
        VEC3 pos;
        VEC3 toCamera;

        AddScaled(&pos, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up, 0.4f);
        Subtract(&toCamera, (const VEC3 *)&GetCameraMatrix()->pos, &pos);
        SetLength(&toCamera, -0.5f);
        Add(&pos, &pos, &toCamera);
        DrawGlows(state->glows, &pos, D_L01_002AE578);
        if (DistanceSquared((const VEC3 *)&self->matrix.pos, (const VEC3 *)&player->matrix.pos) <= 2.25f) {
            VEC3 offset;

            self->mode = 1;
            Scale(&offset, (const VEC3 *)&self->matrix.forward, D_L01_0026CB88);
            Copy3((VEC3 *)&self->matrix.pos, &state->playerPos);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, self);
            Add((VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.pos, &offset);
            MOBY_SetEnemyCanUpdate__Fb(0);
            if (G_levelId == 1) {
                VEC3 spot;

                spot.x = -45.1f;
                spot.y = 3.5f;
                spot.z = -69.8f;
                if (DistanceSquared(&spot, (const VEC3 *)&player->matrix.pos) < 900.0f) {
                    params->cameraA = 90.0f;
                }
            }
            CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(&D_L01_003B29D0, (const VEC3 *)&self->matrix.pos,
                params->cameraA, params->cameraB, params->cameraC, params->cameraD, params->cameraE);
            CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L01_003B29D0);
            SetActiveState__12StateMachineP5State(&player->states, &player->unk_CB8);
            player->flags &= ~2;
            player->anim = 153;
            SnapAnim(player->moby, 153);
            SnapAnim(self, 1);
            LevelMusic_Fade__FUib(0, 0);
            PLAYER_SetUserCam__Fb(1);
        }
        break;
    }

    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            TitaniumBolt_Finish__FP4Moby(self);
        } else {
            PLAYER_SetUserCam__Fb(1);
        }
        break;
    }
}

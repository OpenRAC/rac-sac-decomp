/* TimedButtonController_StartIntro__FP4Moby -- 816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the intro of a section: plays the player's first animation, aims the
 * camera at the player and places the player, stopped, on the controller.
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

typedef struct SectionInfo {
    unsigned int introAnim; /* 0x00 */
    char pad_04[0x8];
    unsigned int loseAnim; /* 0x0C */
    unsigned int winAnim; /* 0x10 */
    int firstBeat; /* 0x14 */
    float damage; /* 0x18 */
} SectionInfo;

typedef struct TimedButtonParams {
    MATRIX4 *camera; /* 0x00 */
    int song; /* 0x04 */
    unsigned char cameraFollows; /* 0x08 */
    unsigned char stopsSong; /* 0x09 */
    unsigned char movesInIntro; /* 0x0A */
    unsigned char stopsMoveAtEnd; /* 0x0B */
    unsigned char movesAtEnd; /* 0x0C */
    unsigned char keepsPlayerState; /* 0x0D */
    unsigned char keepsEndAnim; /* 0x0E */
    unsigned char damagesPlayer; /* 0x0F */
    unsigned char waitsForInputs; /* 0x10 */
} TimedButtonParams;

struct Moby;

typedef struct TimedButtonState {
    const SectionInfo *section; /* 0x00 */
    void (*finished)(struct Moby *self, struct Moby *owner, int result, float beat); /* 0x04 */
    struct Moby *owner; /* 0x08 */
    int result; /* 0x0C */
    char pad_10[0xC];
    unsigned char inputsPending; /* 0x1C */
} TimedButtonState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    TimedButtonParams *params; /* 0x54 */
    TimedButtonState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x6C];
    VEC3 velocity; /* 0x0AC */
    char pad_0B8[0x7C];
    float moveSpeed; /* 0x134 */
    float moveSpeedTarget; /* 0x138 */
    float moveSpeedRate; /* 0x13C */
    char pad_140[0x28];
    float unk_168; /* 0x168 */
    char pad_16C[0xF4];
    Moby *moby; /* 0x260 */
    char pad_264[0x64];
    VEC3 unk_2C8; /* 0x2C8 */
    char pad_2D4[0xE80];
    char animTranslator[0x4]; /* 0x1154 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 g_zeroVec3;

extern float sqrtf(float x);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void AnimTranslator_Start__FP14AnimTranslatorb(void *translator, int restart);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

void TimedButtonController_StartIntro__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    TimedButtonState *state = self->state;
    TimedButtonParams *params = self->params;

    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, state->section->introAnim, 0.0f);
    if (params->camera != 0) {
        if (params->cameraFollows) {
            LookAt(params->camera, &player->matrix.pos, &G_UpVector);
        }
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
    }
    if (params->movesInIntro) {
        AnimTranslator_Start__FP14AnimTranslatorb(player->animTranslator, 1);
    }
    Copy3(&player->velocity, &g_zeroVec3);
    player->unk_168 = 0.0f;
    player->moveSpeed = 0.0f;
    player->moveSpeedTarget = 0.0f;
    player->moveSpeedRate = 0.0f;
    Copy3(&player->unk_2C8, &g_zeroVec3);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, self);
    self->mode = 2;
}

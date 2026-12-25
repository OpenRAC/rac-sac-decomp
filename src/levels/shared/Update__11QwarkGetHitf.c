/* Update__11QwarkGetHitf -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the hit animation of Qwark plays, pushes him away from the hit; near its end the
 * stick controls him again.
 * The y of the direction is written twice, first negated and then as zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                            /* 0x48 */
} Moby;

typedef struct QWARK {
    char pad_000[0x134];
    EasedValue moveSpeed;                   /* 0x134 */
    char pad_14C[0x18];
    float stick;                            /* 0x164 */
    char pad_168[0xF8];
    Moby *moby;                             /* 0x260 */
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x14];
    VEC3 hitDir;                            /* 0x27C */
} QWARK;

typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkGetHit {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkGetHit;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern void QWARK_UpdateControlsNormal_Analog__FP5QWARK(QWARK *player);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration,
    float deceleration, float maxSpeed);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(QWARK *player, VEC4 *dir, float speed);
extern float sqrtf(float x);

static __inline__ void Negate(VEC4 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void Update__11QwarkGetHitf(QwarkGetHit *self, float time)
{
    VEC4 dir;
    QWARK *player = self->states->player;
    float animTime = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

    if (!ANIM_IsBlending__FPC10ANIM_Mixer(player->moby->mixer) && animTime > 0.8333333f) {
        QWARK_UpdateControlsNormal_Analog__FP5QWARK(player);
    } else {
        player->stick = 1.0f;
        if (animTime < 0.4f) {
            player->moveSpeed.target = 0.05f;
        } else {
            player->moveSpeed.target = 0.0f;
        }
        GU_AccelDescelFrameCorrect__FPffT0fff(&player->moveSpeed.value, player->moveSpeed.target,
            &player->moveSpeed.speed, player->moveSpeed.acceleration, player->moveSpeed.deceleration,
            player->moveSpeed.maxSpeed);
        Negate(&dir, &player->hitDir);
        dir.y = 0.0f;
        dir.w = 0.0f;
        Normalize(&dir);
        PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(player, &dir, player->moveSpeed.value);
    }
    player->flags |= 2;
}

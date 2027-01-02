/* Update__14GCP_MeleeStateP16GiantClankPlayer -- 1040 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Melee combo of the giant Clank: steers toward the target early in an attack,
 * queues and starts the next attack of the combo, ends the state when the attack is over
 * or the stick is pushed late in it, and moves him forward during the lunge.
 * The duration of a new animation is asked for and not used.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;            /* 0x10 */
} AnimState;

struct Moby {
    char pad_00[0x20];
    VEC3 facing;            /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0xC];
    AnimState *animState;   /* 0x48 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    unsigned int flags;             /* 0x264 */
    char pad_268[0x8D0];
    unsigned int buttons;           /* 0xB38 */
    float stickLength;              /* 0xB3C */
    VEC2 stick;                     /* 0xB40 */
    float stickYaw;                 /* 0xB48 */
    unsigned char unk_B4C;          /* 0xB4C */
    char pad_B4D[0x4B];
    VEC3 push;                      /* 0xB98 */
    char pad_BA4[0x18];
    int anim;                       /* 0xBBC */
} GiantClankPlayer;

typedef struct TargetConfig {
    int unk_00[4];
} TargetConfig;

typedef struct ComboStep {
    int attack;             /* 0x00 */
    float distance;         /* 0x04 */
    TargetConfig target;    /* 0x08 */
} ComboStep;

typedef struct MeleeAttack {
    int anim;               /* 0x00 */
    float lungeStart;       /* 0x04 */
    float lungeEnd;         /* 0x08 */
    float steerEnd;         /* 0x0C */
    int unk_10[2];
    float cancelTime;       /* 0x18 */
    int unk_1C[2];
    float blendStart;       /* 0x24 */
    float animSpeed;        /* 0x28 */
    int unk_2C[2];
} MeleeAttack;

typedef struct MeleeState {
    int unk_00;
    ComboStep *combo;       /* 0x04 */
    Moby *target;           /* 0x08 */
    int comboLength;        /* 0x0C */
    int step;               /* 0x10 */
    unsigned char queued;   /* 0x14 */
    float speed;            /* 0x18 */
    float acceleration;     /* 0x1C */
    float lungeStart;       /* 0x20 */
    float lungeEnd;         /* 0x24 */
} MeleeState;

extern MeleeAttack D_L05_00238238[];
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *player);
extern float GCP_AnimGetDuration__FP16GiantClankPlayer(GiantClankPlayer *player);
extern float GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(GiantClankPlayer *player, int anim);
extern void GCP_ClearHitMoby__FP16GiantClankPlayer(GiantClankPlayer *player);
extern Moby *Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(GiantClankPlayer *player, const TargetConfig *config);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *player, const VEC3 *direction);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ int IsAnimating(const GiantClankPlayer *player)
{
    return player->anim != -1;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void SteerAlong(GiantClankPlayer *player, const VEC3 *direction)
{
    float yaw;
    float cosine;

    yaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(player, direction);
    player->stickYaw = yaw;
    cosine = cosf(yaw);
    player->stick.y = SinFromCos(yaw, cosine);
    player->stick.x = cosine;
    player->stickLength = 1.0f;
}

static __inline__ void StartAttack(MeleeState *self, GiantClankPlayer *player, int step)
{
    const MeleeAttack *attack;
    float start;
    float end;
    float distance;
    float duration;
    float rate;
    float speed;

    self->step = step;
    attack = &D_L05_00238238[self->combo[step].attack];
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, attack->anim, attack->blendStart, 0.15f);
    player->moby->animState->speed = attack->animSpeed;
    GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(player, attack->anim);
    start = attack->lungeStart;
    self->lungeStart = start;
    end = attack->lungeEnd;
    self->lungeEnd = end;
    distance = self->combo[step].distance;
    duration = end - start;
    rate = 1.0f / duration;
    self->queued = 0;
    speed = 2.0f * distance * rate;
    self->speed = speed * (1.0f / 25.0f);
    self->acceleration = -speed * rate * (1.0f / 25.0f) * (1.0f / 25.0f);
    GCP_ClearHitMoby__FP16GiantClankPlayer(player);
    self->target = Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(player, &self->combo->target);
}

int Update__14GCP_MeleeStateP16GiantClankPlayer(MeleeState *self, GiantClankPlayer *player)
{
    const MeleeAttack *attack = &D_L05_00238238[self->combo[self->step].attack];
    float time;

    player->flags |= 2;
    player->unk_B4C = 0;
    time = GCP_AnimGetTime__FP16GiantClankPlayer(player) + 1.0f / 25.0f;
    if (time < attack->steerEnd && IsAnimating(player)) {
        if (self->target != 0) {
            VEC3 direction;

            Subtract(&direction, &self->target->pos, &player->pos);
            SteerAlong(player, &direction);
        } else {
            player->stickLength = 0.0f;
        }
    }
    if (self->step + 1 < self->comboLength && time > self->lungeEnd - 0.2f) {
        if (player->buttons & 0x20) {
            self->queued = 1;
        }
    }
    if (self->queued && time > self->lungeEnd) {
        StartAttack(self, player, self->step + 1);
    } else {
        if (time > attack->cancelTime && player->stickLength > 0.0001f) {
            return 1;
        }
        if (time > GCP_AnimGetDuration__FP16GiantClankPlayer(player)) {
            if (player->stickLength > 0.0001f) {
                return 1;
            }
            return 0;
        }
    }
    if (time > self->lungeStart && time < self->lungeEnd) {
        float acceleration = self->acceleration;
        float speed = self->speed;

        AddScaled(&player->push, &player->moby->facing, acceleration * 0.5f + speed);
        self->speed = speed + acceleration;
    }
    return -1;
}

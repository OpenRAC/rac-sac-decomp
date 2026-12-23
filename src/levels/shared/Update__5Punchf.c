/* Update__5Punchf -- 840 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player during a punch: towards the target or straight ahead while the
 * lunge lasts, then by the stick, and keeps the player on the ground.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct EasedValue {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
} EasedValue;

/* The stick direction, as the player's input keeps it. */
typedef struct StickInput {
    VEC4 direction;                 /* 0x00 */
    float strength;                 /* 0x10 */
} StickInput;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x40];
    StickInput stick;               /* 0x080 */
    char pad_094[0x64];
    VEC4 moveDir;                   /* 0x0F8 */
    VEC4 moveDirTarget;             /* 0x108 */
    char pad_118[0x1C];
    EasedValue moveSpeed;           /* 0x134 */
    char pad_13C[0x28];
    float strength;                 /* 0x164 */
    char pad_168[0x8];
    VEC4 previousPos;               /* 0x170 */
    char pad_180[0x54];
    EasedValue easedHeight;         /* 0x1D4 */
    char pad_1DC[0x84];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct PunchConfig {
    char pad_00[0x20];
    float lungeStart;               /* 0x20 */
    float lungeEnd;                 /* 0x24 */
    float lungeSpeed;               /* 0x28 */
    float groundRadius;             /* 0x2C */
} PunchConfig;

typedef struct PunchData {
    Moby *target;                   /* 0x00 */
} PunchData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PunchData *data;                /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    const PunchConfig *config;      /* 0x0C */
} State;

extern const VEC4 G_AtVector;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *player);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    PLAYER *player, float *height, float radius, float range, float *distance, int *status,
    VEC3 *normal);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void NormalizeTo(VEC4 *out, const VEC4 *in)
{
    float len2;
    float inv;

    len2 = in->x * in->x + in->y * in->y + in->z * in->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    Scale(out, in, inv);
}

void Update__5Punchf(State *self, float deltaTime)
{
    PLAYER *player = self->machine->player;
    VEC4 move;
    float height;
    float distance;
    int status;
    float time;
    PunchData *data;

    player->abilities |= 2;
    time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
    data = self->machine->data;
    if (time <= self->config->lungeEnd) {
        Moby *target = data->target;

        if (target != 0) {
            Subtract(&player->moveDirTarget, &target->matrix.pos, &player->matrix.pos);
            AddScaled(&player->moveDirTarget, &player->moveDirTarget, &player->matrix.up,
                      Dot(&player->matrix.up, &player->moveDirTarget));
            player->strength = 1.0f;
        } else {
            Copy3(&player->moveDirTarget, &player->matrix.forward);
        }
        if (time >= self->config->lungeStart) {
            player->moveSpeed.target = self->config->lungeSpeed;
        } else {
            player->moveSpeed.target = 0.0f;
        }
    } else {
        move = player->stick.direction;
        player->moveSpeed.target = 0.0f;
        player->strength = player->stick.strength;
        if (player->stick.strength != 0.0f) {
            move.y = 0.0f;
            NormalizeTo(&player->moveDirTarget, &move);
        } else {
            Copy4(&player->moveDirTarget, &G_AtVector);
        }
    }
    PLAYER_GainDampControlDirStr__FP6PLAYER(player);
    Scale(&move, &player->moveDir, player->moveSpeed.value);
    Add(&player->matrix.pos, &player->matrix.pos, &move);
    if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
            player, &height, self->config->groundRadius, 0.75f, &distance, &status, 0) == 0
        && !(height - player->matrix.pos.y >= 0.25f)) {
        player->easedHeight.target = height;
    } else {
        Copy3(&player->matrix.pos, &player->previousPos);
    }
}

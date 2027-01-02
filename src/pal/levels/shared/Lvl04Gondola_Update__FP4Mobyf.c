/* Lvl04Gondola_Update__FP4Mobyf -- 1592 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades the gondola in or out, moves it along its curve at a speed set by the curve
 * points, and carries the player who stands on it.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    int flagsLow : 6;               /* 0x64 */
    int visible : 1;
    int flagsHigh : 25;
    unsigned int color;             /* 0x68 */
    char pad_6C[0x4];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    const float *speed;             /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[0x4];
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct GondolaState {
    char pad_00[0x18];
    const void *trigger;            /* 0x18 */
    const Curve *curve;             /* 0x1C */
    Moby *follower;                 /* 0x20 */
    Moby *wallPusher;               /* 0x24 */
    float speedScale;               /* 0x28 */
    float speed;                    /* 0x2C */
    float targetSpeed;              /* 0x30 */
    float carryScale;               /* 0x34 */
    float size;                     /* 0x38 */
    VEC3 target;                    /* 0x3C */
    float turnSpeed;                /* 0x48 */
    float turnAngle;                /* 0x4C */
    unsigned char hasCollision;     /* 0x50 */
    char pad_51[0x1];
    unsigned char moved;            /* 0x52 */
    unsigned char inEnemyBounds;    /* 0x53 */
    unsigned char field_54;         /* 0x54 */
    unsigned char curvePoint;       /* 0x55 */
} GondolaState;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x1EC];
    Moby *groundMoby;               /* 0x22C */
    Moby *standMoby;                /* 0x230 */
    char pad_234[0x94];
    VEC3 carryMotion;               /* 0x2C8 */
} PLAYER;

struct SpringParams;

extern PLAYER *g_pActivePlayer;
extern const struct SpringParams D_L10_002AEE58;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const struct SpringParams *spring);
extern int GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *point, float speed, unsigned char *flag, float smooth, int a, VEC3 *b, float *c, int d);
extern void Lvl04Gondola_SetTargetSpeed__FP4Mobyf(Moby *self, float speed);
extern int Lvl04GondolaWallPusher_DidPush__FP4Moby(Moby *self);
extern int Lvl04Gondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *self, VEC4 *point, unsigned char clamp);
extern void Lvl04Gondola_Moved__FP4Moby(Moby *self);
extern void Lvl04Gondola_DrawEngines__FP4Moby(Moby *self);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *add)
{
    v->x += add->x;
    v->y += add->y;
    v->z += add->z;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* A truth value of one byte, returned as such. */
typedef struct Bool {
    unsigned char value;
} Bool;

/* A player who was inside is kept inside, unless a wall was pushed. */
static __inline__ Bool ShouldClamp(const GondolaState *state, int didPush)
{
    Bool clamp;

    clamp.value = 0;
    if (state->inEnemyBounds)
        clamp.value = !didPush;
    return clamp;
}

static __inline__ int IsNearZero(float value)
{
    return fabsf(value) <= 0.00001f;
}

void Lvl04Gondola_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    GondolaState *state = self->state;

    state->moved = 0;
    switch (self->mode) {
    case 0:
        self->timer += 1.0f;
        if (self->timer > 1.5f * 25.0f) {
            self->timer = 1.5f * 25.0f;
            self->mode = 1;
        }
        break;
    case 2:
        self->timer -= 1.0f;
        if (self->timer < 0.0f)
            self->timer = 0.0f;
        break;
    }

    if (self->timer != 0.0f)
        self->color = ((int)(self->timer * 255.0f * (1.0f / (1.5f * 25.0f))) << 24) | 0xFFFFFF;
    self->visible = self->timer != 0.0f;

    if (state->curve != 0) {
        VEC3 oldPos;
        VEC3 motion;
        PLAYER *player;
        int oldPoint;
        int didPush;

        Copy3(&oldPos, &self->matrix.pos);
        oldPoint = state->curvePoint;
        if (GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(&self->matrix.pos, &state->target,
                state->curve, &state->curvePoint, state->speed, &state->field_54, 1.05f, 1, 0, 0, 1)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(self, &state->turnSpeed, &state->turnAngle,
                                                                   &state->target, &D_L10_002AEE58);
        if (state->size != 0.0f) {
            SetLength(&self->matrix.forward, state->size);
            SetLength(&self->matrix.up, state->size);
            SetLength(&self->matrix.right, state->size);
        }

        if (oldPoint != state->curvePoint) {
            const float *pointSpeed = state->curve->points[state->curvePoint].speed;

            if (pointSpeed != 0) {
                float speed = *pointSpeed;
                unsigned char stops = IsNearZero(speed);

                if (stops) {
                    self->mode = 2;
                } else {
                    speed *= state->speedScale;
                    state->targetSpeed = speed;
                    if (state->follower != 0)
                        Lvl04Gondola_SetTargetSpeed__FP4Mobyf(state->follower, speed);
                }
            }
        }

        if (state->speed > state->targetSpeed) {
            state->speed -= 0.05f;
            if (state->speed < state->targetSpeed)
                state->speed = state->targetSpeed;
        } else if (state->speed < state->targetSpeed) {
            state->speed += 0.05f;
            if (state->speed > state->targetSpeed)
                state->speed = state->targetSpeed;
        }

        player = g_pActivePlayer;
        if (CLANK_IsOnGround__FP6PLAYER(player) && player->groundMoby == self) {
            Subtract(&motion, &self->matrix.pos, &oldPos);
            AddTo(&player->carryMotion, &motion);
        } else if (state->trigger != 0 && player->groundMoby == self
                   && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->trigger, &self->matrix.pos)) {
            Subtract(&motion, &self->matrix.pos, &oldPos);
            Scale(&motion, state->carryScale);
            AddTo(&player->carryMotion, &motion);
        }

        didPush = 0;
        if (state->wallPusher != 0)
            didPush = Lvl04GondolaWallPusher_DidPush__FP4Moby(state->wallPusher);

        if (CLANK_IsOnGround__FP6PLAYER(player) && player->standMoby == self) {
            int inBounds = Lvl04Gondola_IsInEnemyBounds__FP4MobyP4VEC3b(self, &player->matrix.pos,
                                                                       ShouldClamp(state, didPush).value);

            if (inBounds)
                state->inEnemyBounds = inBounds;
        } else {
            state->inEnemyBounds = 0;
        }

        if (state->hasCollision)
            Lvl04Gondola_Moved__FP4Moby(self);
        state->moved = 1;
    }
    Lvl04Gondola_DrawEngines__FP4Moby(self);
}

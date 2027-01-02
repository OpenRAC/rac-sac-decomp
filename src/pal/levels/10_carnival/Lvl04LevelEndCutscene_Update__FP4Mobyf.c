/* Lvl04LevelEndCutscene_Update__FP4Mobyf -- 2088 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the end of the carnival level: keeps gondolas coming, waits for one under
 * the drop point, lands the player on it, turns the camera target after the
 * player, then fades out and completes the level.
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

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x1];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct LevelEndParams *params; /* 0x54 */
    struct LevelEndState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

struct Curve;
struct Trigger;

typedef struct LevelEndParams {
    struct Trigger *trigger; /* 0x00 */
    struct Curve *curve; /* 0x04 */
    Moby *dropPoint; /* 0x08 */
    char pad_0C[0x4];
    Moby *lookAt; /* 0x10 */
} LevelEndParams;

typedef struct LevelEndState {
    float fallSpeed; /* 0x00 */
    float spawnTimer; /* 0x04 */
    unsigned char spawning; /* 0x08 */
    unsigned char spawned; /* 0x09 */
} LevelEndState;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x1EC];
    Moby *ground; /* 0x22C */
    char pad_230[0x30];
    Moby *moby; /* 0x260 */
    unsigned int flags; /* 0x264 */
} PLAYER;

typedef struct CollSurfaceInfo {
    VEC4 normal; /* 0x00 */
    Moby *moby; /* 0x10 */
    int type; /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct ActivePlayer {
    PLAYER *player; /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const VEC3 G_UpVector;
extern float D_L10_002D9CC4;
extern unsigned char g_update_listener_override;

extern float sqrtf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const void *point);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const void *from, float length, int mask, int flags);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void LEVEL_AwardUncollectedBolts__Fv(void);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);
extern int GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(Moby *self, unsigned int state);
extern Moby *Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
    struct Curve *curve, float speed, float scale, int loop, Moby *parent, unsigned int color, int flag,
    unsigned int count, struct Trigger *trigger, float rate, int first, Moby *owner);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns the camera target towards the player. */
static __inline__ void FacePlayer(LevelEndParams *params)
{
    float inv;

    Subtract(&params->lookAt->matrix.forward, &g_pActivePlayer.player->matrix.pos, &params->lookAt->matrix.pos);
    {
        VEC4 *forward = &params->lookAt->matrix.forward;

        inv = 1.0f / Length(forward);
        Scale(forward, inv);
    }
    BuildBasis(&params->lookAt->matrix, &G_UpVector);
}

static __inline__ const VEC4 *GetPosition(const Moby *moby)
{
    return &moby->matrix.pos;
}

static __inline__ void ResetDistance(float *distance)
{
    *distance = 0.0f;
}

void Lvl04LevelEndCutscene_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    LevelEndState *state = self->state;
    LevelEndParams *params = self->params;
    CollSurfaceInfo info;
    VEC3 position;
    float dropDistance;
    float distance;

    if (state->spawning) {
        state->spawnTimer += deltaTime;
        if (state->spawnTimer >= 2.0f) {
            state->spawnTimer = 0.0f;
            Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
                params->curve, 0.300000012f, 0.800000012f, 1, 0, 0xFFFFFFFF, 0, 1, 0, 1.0f, state->spawned ^ 1, 0);
            state->spawned = 1;
        }
    }

    switch (self->mode) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.player->matrix.pos)) {
            Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(self, 1);
        }
        break;

    case 1:
        self->timer += deltaTime;
        if (self->timer >= 5.0f) {
            unsigned char hit;

            ResetDistance(&dropDistance);
            info.type = -1;
            hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &dropDistance, &info, GetPosition(params->dropPoint),
                GetPosition(params->dropPoint)->y - D_L10_002D9CC4, 0x28, 0);
            if (hit && info.type == 2 && info.moby->type->id == 0xDF4130FC) {
                Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(self, 2);
            }
        }
        break;

    case 2: {
        PLAYER *player = g_pActivePlayer.player;
        VEC4 *from = &player->matrix.pos;

        state->fallSpeed += 0.100000001f;
        if (state->fallSpeed > 0.300000012f) {
            state->fallSpeed = 0.300000012f;
        }
        ResetDistance(&distance);
        info.type = -1;
        if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &distance, &info, from, state->fallSpeed, 0x28, 0)) {
            PLAYER *lander = g_pActivePlayer.player;

            AddScaled(&position, from, &G_UpVector, -distance);
            PLAYER_SetPosition__FPC4VEC3(&position);
            Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(self, 3);
            lander->ground = info.moby;
        } else {
            AddScaled(&position, from, &G_UpVector, -state->fallSpeed);
            PLAYER_SetPosition__FPC4VEC3(&position);
        }
        break;
    }

    case 3: {
        PLAYER *player = g_pActivePlayer.player;

        player->flags |= 0x800002;
        FacePlayer(params);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(self, 4);
        }
        break;
    }

    case 4:
        g_pActivePlayer.player->flags |= 0x800002;
        FacePlayer(params);
        self->timer += deltaTime;
        if (self->timer >= 2.0f) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                LEVEL_OnSuccessfulCompletion__Fv();
                LEVEL_AwardUncollectedBolts__Fv();
                UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(11);
                GLOBALVARS_SetCanGoToLevel__FUib(11, 1);
                g_update_listener_override = 0;
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
}

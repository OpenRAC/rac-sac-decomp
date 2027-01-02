/* Lvl07Elevator_Update__FP4Mobyf -- 2000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the vault elevator: waits for the player to stand on it or calls it to
 * the player's floor, moves it along its curve with the player on board, stops
 * it for the enemy waves on the way, and slides its four doors.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;
typedef struct Trigger Trigger;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SoundHandle {
    int value;
} SoundHandle;

typedef struct Curve {
    char pad_00[0x14];
    unsigned char pointCount;       /* 0x14 */
} Curve;

typedef struct WaveSlot {
    Moby *enemy;                    /* 0x00 */
    char pad_04[0x1C];
} WaveSlot;

#define WAVE_SLOTS 12

typedef struct WaveState {
    WaveSlot slots[WAVE_SLOTS];     /* 0x00 */
} WaveState;

typedef struct ElevatorParams {
    Trigger *stopTriggers[2];       /* 0x00 */
    Moby *fallWaves[2];             /* 0x08 */
    Curve *curve;                   /* 0x10 */
    Moby *waves[3];                 /* 0x14 */
    Moby *doors[4];                 /* 0x20 */
    Trigger *exitTrigger;           /* 0x30 */
} ElevatorParams;

typedef struct ElevatorState {
    char pad_00[0x18];
    float speed;                    /* 0x18 */
    float doorHeight;               /* 0x1C */
    unsigned char curvePoint;       /* 0x20 */
    unsigned char stage;            /* 0x21 */
    unsigned char forward;          /* 0x22 */
    unsigned char started;          /* 0x23 */
    int moveSound;                  /* 0x24 */
    int warmupSound;                /* 0x28 */
} ElevatorState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x1D4 - 0x3C];
    float groundHeight;             /* 0x1D4 */
    float floorHeight;              /* 0x1D8 */
    float fallSpeed;                /* 0x1DC */
    char pad_1E0[0x22C - 0x1E0];
    Moby *standingOn;               /* 0x22C */
    char pad_230[0x264 - 0x230];
    unsigned int flags;             /* 0x264 */
    char pad_268[0x2C8 - 0x268];
    VEC3 moveOffset;                /* 0x2C8 */
    char pad_2D4[0x3A8 - 0x2D4];
    VEC3 cameraOffset;              /* 0x3A8 */
} PLAYER;

enum {
    ELEVATOR_AT_BOTTOM = 0,
    ELEVATOR_MOVING = 1,
    ELEVATOR_AT_TOP = 2,
    ELEVATOR_WAVE = 3,
    ELEVATOR_WAIT_EXIT = 4
};

extern PLAYER *g_pActivePlayer;
extern SoundHandle G_invalidSoundHandle;
extern float D_L19_002B6B4C;
extern const SOUND_ASSET_HANDLE D_L19_003BF050;
extern const SOUND_ASSET_HANDLE D_L19_003BF058;

extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve, unsigned char *point, float speed, int forward, VEC3 *direction, float *distance, int stopAtEnd);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *center, float inner, float outer, float force, float a, float b, float c);
extern int Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(Moby *self, VEC3 *point, int clamp);
extern void Lvl07Elevator_StartMoving__FP4Moby(Moby *self);
extern void Lvl07Elevator_Moved__FP4Moby(Moby *self);
extern void Lvl07FallWave_TheyAllFallDown__FP4Moby(Moby *self);

#define SHOW_ELEVATOR_HELP() \
    do { \
        HUDHELP_showHelp__FPCciUibT3("ht_vault_elevator", -0x16A, 0xFFFFFFFF, 0, 0); \
    } while (0)

#define CANCEL_START(state) \
    do { \
        (state)->started = 0; \
        if ((state)->warmupSound != G_invalidSoundHandle.value) { \
            MOBY_StopSound__FUi((state)->warmupSound); \
        } \
    } while (0)

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_Sub(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void VEC_Add(VEC3 *dst, const VEC3 *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

static __inline__ int CountEnemies(Moby *wave)
{
    WaveState *state = wave->state;
    int count = 0;
    unsigned int i;

    for (i = 0; i < WAVE_SLOTS; i++) {
        if (state->slots[i].enemy != 0) {
            count++;
        }
    }
    return count;
}

static __inline__ void PlaceDoors(Moby *self, ElevatorParams *params, ElevatorState *state)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        VEC_Copy(&params->doors[i]->pos, &self->pos);
        params->doors[i]->pos.y = self->pos.y + state->doorHeight;
    }
}

static __inline__ int FollowCurve(VEC3 *pos, ElevatorParams *params, ElevatorState *state)
{
    return GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(pos, params->curve, &state->curvePoint, state->speed, state->forward, 0, 0, 1);
}

static __inline__ void ChooseDirection(Moby *self, ElevatorParams *params, ElevatorState *state)
{
    if (self->mode == ELEVATOR_AT_BOTTOM) {
        state->curvePoint = 0;
        state->forward = 1;
    } else {
        state->forward = 0;
        state->curvePoint = params->curve->pointCount - 1;
    }
}

void Lvl07Elevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    unsigned int i;

    switch (self->mode) {
    case ELEVATOR_AT_BOTTOM:
    case ELEVATOR_AT_TOP:
        if (player->standingOn == self && Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(self, &player->pos, 0)) {
            if (!state->started) {
                if (self->timer > 1.0f && CountEnemies(params->waves[2]) == 0) {
                    ChooseDirection(self, params, state);
                    SHOW_ELEVATOR_HELP();
                    MOBY_StopSound__FUi(state->warmupSound);
                    Lvl07Elevator_StartMoving__FP4Moby(self);
                    self->timer = 0.0f;
                    state->started = 1;
                } else {
                    self->timer += dt;
                    if (state->warmupSound == G_invalidSoundHandle.value) {
                        state->warmupSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF058, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    }
                }
            }
        } else {
            VEC3 *playerPos = &g_pActivePlayer->pos;

            if ((self->mode == ELEVATOR_AT_BOTTOM && playerPos->y > 35.0f)
                || (self->mode == ELEVATOR_AT_TOP && playerPos->y < 8.0f)) {
                ChooseDirection(self, params, state);
                Lvl07Elevator_StartMoving__FP4Moby(self);
                SHOW_ELEVATOR_HELP();
                self->timer = 0.0f;
            }
            CANCEL_START(state);
        }
        break;

    case ELEVATOR_MOVING: {
        VEC3 oldPos;
        VEC3 delta;

        VEC_Copy(&oldPos, &self->pos);
        if (state->speed < 2.0f * (1.0f / 25.0f)) {
            state->speed += 1.0f / 25.0f;
            if (state->speed > 2.0f * (1.0f / 25.0f)) {
                state->speed = 2.0f * (1.0f / 25.0f);
            }
        }
        if (FollowCurve(&self->pos, params, state)) {
            self->mode = state->forward ? ELEVATOR_AT_TOP : ELEVATOR_AT_BOTTOM;
            CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&self->pos, 400.0f, 1600.0f, 100.0f, 4.0f, 6.0f, 1.2f);
            MOBY_StopSound__FUi(state->moveSound);
            state->moveSound = G_invalidSoundHandle.value;
        }
        Lvl07Elevator_Moved__FP4Moby(self);

        if (player->standingOn == self) {
            VEC_Sub(&delta, &self->pos, &oldPos);
            VEC_Add(&player->cameraOffset, &delta);
            if (player->flags & 2) {
                player->floorHeight = player->groundHeight = self->pos.y + 0.22f;
                player->pos.y = self->pos.y + 0.22f;
                player->fallSpeed = 0.0f;
                delta.y = 0.0f;
            }
            VEC_Add(&player->moveOffset, &delta);
            player->flags |= 0x800000;
            Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(self, &player->pos, 1);

            if (state->stage < 2) {
                if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->stopTriggers[state->stage], &self->pos)) {
                    Lvl07FallWave_TheyAllFallDown__FP4Moby(params->fallWaves[state->stage]);
                    state->speed = 0.0f;
                    self->mode = ELEVATOR_WAVE;
                    MOBY_StopSound__FUi(state->moveSound);
                    state->moveSound = G_invalidSoundHandle.value;
                    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&self->pos, 400.0f, 1600.0f, 100.0f, 4.0f, 6.0f, 1.2f);
                }
            }
        } else if (!state->forward
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exitTrigger, &player->pos)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exitTrigger, &self->pos)) {
            self->mode = ELEVATOR_WAIT_EXIT;
            MOBY_StopSound__FUi(state->moveSound);
            state->moveSound = G_invalidSoundHandle.value;
        }
        break;
    }

    case ELEVATOR_WAIT_EXIT:
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exitTrigger, &player->pos) || player->standingOn == self) {
            Lvl07Elevator_StartMoving__FP4Moby(self);
        }
        break;

    case ELEVATOR_WAVE:
        if (CountEnemies(params->waves[state->stage]) == 0) {
            Lvl07Elevator_StartMoving__FP4Moby(self);
            state->stage++;
        }
        for (i = 0; i < WAVE_SLOTS; i++) {
            Moby *enemy = ((WaveState *)params->waves[state->stage]->state)->slots[i].enemy;

            if (enemy != 0 && (enemy->flags & 0xF) == 1) {
                Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(self, &enemy->pos, 1);
            }
        }
        Lvl07Elevator_IsInPlatformBounds__FP4MobyP4VEC3b(self, &player->pos, 1);
        break;
    }

    if (self->mode == ELEVATOR_AT_BOTTOM || self->mode == ELEVATOR_AT_TOP) {
        if (state->doorHeight > -0.507f) {
            state->doorHeight -= 0.11f;
            if (state->doorHeight < -0.507f) {
                state->doorHeight = -0.507f;
            }
        }
    } else {
        if (state->doorHeight < 0.0f) {
            state->doorHeight += 0.11f;
            if (state->doorHeight > 0.0f) {
                state->doorHeight = D_L19_002B6B4C;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF050, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
    }

    PlaceDoors(self, params, state);
}

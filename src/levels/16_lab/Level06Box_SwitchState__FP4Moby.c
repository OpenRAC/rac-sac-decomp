/* Level06Box_SwitchState__FP4Moby -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a box from one phase to the next: rising, held up by its jets, falling
 * and at rest, as its source is switched and the box is in its trigger.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Level06Box_Init__FP4Moby.c.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct JET_Effect {
    char pad_00[0x68];
} JET_Effect;

typedef struct BoxState {
    char pad_000[0x18];
    JET_Effect jets[4];             /* 0x018 */
    VEC3 velocity;                  /* 0x1B8 */
    unsigned int sound;             /* 0x1C4 */
    unsigned char size;             /* 0x1C8 */
    unsigned char field_1C9;        /* 0x1C9 */
    char pad_1CA[2];
    float height;                   /* 0x1CC */
} BoxState;

struct Trigger;

typedef struct BoxParams {
    Moby *source;                   /* 0x00 */
    struct Trigger *trigger;        /* 0x04 */
    char pad_08[8];
    unsigned char released;         /* 0x10 */
} BoxParams;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *carried;                  /* 0x22C */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    int bank;                       /* 0x00 */
    int index;                      /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Flag {
    unsigned char value;            /* 0x00 */
} Flag;

enum { PHASE_RISE, PHASE_HOVER, PHASE_FALL, PHASE_REST };

extern PLAYER *g_pActivePlayer;
extern VEC3 G_ZeroVector;
extern const float D_L16_002B9600[];        /* the height each size rises to */
extern const float D_L16_002B9630[];        /* the speed it rises with */
extern const float D_L16_002B9640[];        /* the speed it hovers with */
extern SOUND_ASSET_HANDLE D_L16_003BC858;   /* the jets */
extern SOUND_ASSET_HANDLE D_L16_003BC860;   /* the landing */

extern void MOBY_StopSound__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range,
    unsigned char priority, int loop);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern int Level06Box_HandleFloorCollision__FP4Moby(Moby *self);

static __inline__ Flag IsNear(float a, float b)
{
    Flag result;

    result.value = __builtin_fabsf(a - b) <= 0.00001f;
    return result;
}

void Level06Box_SwitchState__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    BoxParams *params = self->params;
    BoxState *state = self->state;

    switch (self->phase) {
    case PHASE_RISE:
        if (params->source != 0 && params->source->mode == 0) {
            self->phase = PHASE_FALL;
            MOBY_StopSound__FUi(state->sound);
        } else if (IsNear(state->height, D_L16_002B9600[state->size]).value) {
            state->velocity.y = D_L16_002B9640[state->size];
            self->phase = PHASE_HOVER;
        }
        break;
    case PHASE_HOVER:
        if (params->source != 0 && params->source->mode == 0) {
            self->phase = PHASE_FALL;
            MOBY_StopSound__FUi(state->sound);
        }
        break;
    case PHASE_FALL:
        if (!params->released && params->source != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &self->pos)
            && params->source->mode == 1 && player->carried != self) {
            state->velocity.y = D_L16_002B9630[state->size];
            self->phase = PHASE_RISE;
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC858, 1.0f, 1.0f,
                                                                               1, 1.0f, 0, 0);
        } else if (Level06Box_HandleFloorCollision__FP4Moby(self)) {
            state->velocity.y = 0.0f;
            state->height = 0.0f;
            self->phase = PHASE_REST;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC860, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            if (params->released && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &self->pos))
                params->released = 0;
        }
        break;
    case PHASE_REST:
        if (!params->released && params->source != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &self->pos)
            && params->source->mode == 1 && player->carried != self) {
            state->velocity.y = D_L16_002B9630[state->size];
            self->phase = PHASE_RISE;
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003BC858, 1.0f, 1.0f,
                                                                               1, 1.0f, 0, 0);
            if (state->field_1C9) {
                state->field_1C9 = 0;
                state->velocity.x = G_ZeroVector.x;
                state->velocity.z = G_ZeroVector.z;
            }
        } else if (params->released) {
            if (!Level06Box_HandleFloorCollision__FP4Moby(self))
                self->phase = PHASE_FALL;
        }
        break;
    }
}

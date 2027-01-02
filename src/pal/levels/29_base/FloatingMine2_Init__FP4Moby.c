/* FloatingMine2_Init__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clears the state of the mine, sets up the spring that makes it bob and gives
 * it its colour. Fails when its trigger or the leak it opens is missing.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

typedef struct Flashlight Flashlight;

typedef struct FloatingMine2State {
    Flashlight *flashlight;         /* 0x00 */
    unsigned char hasFlashlight;    /* 0x04 */
    VEC3 lightPos;                  /* 0x08 */
    float damping;                  /* 0x14 */
    EffectCallbackManager effects;  /* 0x18 */
    float bobSpeed;                 /* 0x1C */
    float baseHeight;               /* 0x20 */
    float bobOffset;                /* 0x24 */
    unsigned int sound;             /* 0x28 */
} FloatingMine2State;

typedef struct FloatingMine2Params {
    void *trigger;                  /* 0x00 */
    char pad_04[4];
    struct Moby *leak;              /* 0x08 */
} FloatingMine2Params;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FloatingMine2Params *params;    /* 0x54 */
    FloatingMine2State *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

typedef struct SpringCoef {
    float posFromPos;               /* 0x00 */
    float posFromVel;               /* 0x04 */
    float velFromPos;               /* 0x08 */
    float velFromVel;               /* 0x0C */
} SpringCoef;

typedef struct SoundHandle {
    unsigned int value;             /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern SpringCoef D_L29_003C6B28;
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float frequency, float damping,
                                                         float step);

int FloatingMine2_Init__FP4Moby(Moby *self)
{
    FloatingMine2Params *params = self->params;
    FloatingMine2State *state = self->state;

    if (params->leak != 0 && params->trigger != 0) {
        state->damping = 0.0f;
        state->flashlight = 0;
        state->hasFlashlight = 0;
        state->effects.head = 0;
        state->bobSpeed = 0.0f;
        state->baseHeight = self->pos.y - 0.7f;
        state->bobOffset = 0.7f;
        state->sound = G_invalidSoundHandle.value;
        MU_UnderdampedSpringSetup__FP11SpringCoefffff(&D_L29_003C6B28, 1.0471976f, state->damping, 1.0f / 25.0f);
        self->color = 0xFF00FF00;
        return 1;
    }
    return 0;
}

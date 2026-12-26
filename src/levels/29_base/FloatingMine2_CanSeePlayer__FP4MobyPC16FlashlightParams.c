/* FloatingMine2_CanSeePlayer__FP4MobyPC16FlashlightParams -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the mine's flashlight, if it has one, falls on the player.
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

typedef struct FlashlightParams FlashlightParams;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(Flashlight *light, const VEC3 *from, const VEC3 *head,
                                                        const VEC3 *feet, int checkWalls);

int FloatingMine2_CanSeePlayer__FP4MobyPC16FlashlightParams(Moby *self, const FlashlightParams *params)
{
    FloatingMine2State *state = self->state;
    int seen;

    if (state->hasFlashlight) {
        VEC3 feet;
        VEC3 head;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &feet);
        head = feet;
        head.y += 0.6f;
        seen = Flashlight_Detect__FP10FlashlightPC4VEC3N21b(state->flashlight, &state->lightPos, &head, &feet, 1);
    } else {
        seen = 0;
    }
    return seen;
}

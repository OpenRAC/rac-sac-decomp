/* GetDesiredState__19SuitDeactivateScene -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows the scene: when the boss reached phase 1 or
 * 2, places the player for the rush sequence, resets the phase and goes to the
 * state kept in the boss; otherwise stays in the scene.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} KlunkParams;

typedef struct {
    char pad_00[0x20];
    int combatState;            /* 0x20 */
    char pad_24[0x58];
    int anim;                   /* 0x7C */
} KlunkState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    KlunkParams *params;        /* 0x54 */
    KlunkState *state;          /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
};

typedef struct {
    MATRIX4 camera;             /* 0x00 */
    float time;                 /* 0x40 */
} SceneData;

typedef struct {
    char pad_00[0xC];
    SceneData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct {
    int unk_00;
    StateContext *context;      /* 0x04 */
} SuitDeactivateScene;

extern void FinalBossFightController_PlacePlayerForRushSequence__FP4Moby(Moby *controller);

void *GetDesiredState__19SuitDeactivateScene(SuitDeactivateScene *self)
{
    Moby *moby = self->context->moby;
    KlunkState *state = moby->state;

    if (moby->phase == 1 || moby->phase == 2) {
        FinalBossFightController_PlacePlayerForRushSequence__FP4Moby(moby->params->controller);
        moby->phase = 0;
        return &state->combatState;
    }
    return self;
}

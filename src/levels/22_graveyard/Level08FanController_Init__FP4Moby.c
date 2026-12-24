/* Level08FanController_Init__FP4Moby -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the air stream of the five fans. The fans run tangled when the level
 * continues at point 3, and run normally when the trigger object is already in
 * mode 2. In the first case the trigger's mode is compared with 2 before 2 is
 * stored, as in the original.
 */

typedef struct Moby Moby;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct MATRIX4 {
    float m[4][4];
} __attribute__((aligned(16))) MATRIX4;

typedef struct FanControllerParams {
    Moby *trigger;                  /* 0x00 */
    Moby *fans[5];                  /* 0x04 */
} FanControllerParams;

typedef struct FanControllerState {
    unsigned int fan;               /* 0x00 */
    unsigned char inCutScene;       /* 0x04 */
} FanControllerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    FanControllerParams *params;    /* 0x54 */
    FanControllerState *state;      /* 0x58 */
};

extern const VEC2 D_L22_002BB0B8;
extern const VEC2 D_L22_002BB0C0;
extern const VEC2 D_L22_002BB0C8;

extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *level, unsigned char *point);
extern void Level08Fan_SetTranslation__FP4MobyPC4VEC2(Moby *fan, const VEC2 *translation);
extern void Level08Fan_Start__FP4Moby(Moby *fan);
extern void Level08Fan_StartTangled__FP4Moby(Moby *fan);

int Level08FanController_Init__FP4Moby(Moby *self)
{
    FanControllerParams *params = self->params;
    FanControllerState *state = self->state;
    MATRIX4 matrix;
    unsigned char point;
    unsigned int i;

    Level08Fan_SetTranslation__FP4MobyPC4VEC2(params->fans[0], &D_L22_002BB0B8);
    Level08Fan_SetTranslation__FP4MobyPC4VEC2(params->fans[1], &D_L22_002BB0C0);
    Level08Fan_SetTranslation__FP4MobyPC4VEC2(params->fans[2], &D_L22_002BB0C0);
    Level08Fan_SetTranslation__FP4MobyPC4VEC2(params->fans[3], &D_L22_002BB0C8);
    Level08Fan_SetTranslation__FP4MobyPC4VEC2(params->fans[4], &D_L22_002BB0C8);
    self->phase = 0;
    state->fan = 0;
    state->inCutScene = 0;
    if (LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &point) && point == 3) {
        self->mode = 2;
        self->phase = 2;
        for (i = 0; i < 5; i++)
            Level08Fan_StartTangled__FP4Moby(params->fans[i]);
        if (params->trigger->mode != 2)
            params->trigger->mode = 2;
    } else if (params->trigger->mode == 2) {
        self->mode = 2;
        self->phase = 2;
        for (i = 0; i < 5; i++)
            Level08Fan_Start__FP4Moby(params->fans[i]);
    }
    return 1;
}

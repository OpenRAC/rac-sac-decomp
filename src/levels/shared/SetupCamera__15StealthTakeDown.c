/* SetupCamera__15StealthTakeDown -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the camera cut of the takedown: tries both cut positions at three angles
 * on either side of the player and keeps the first one that is not blocked.
 */

typedef struct CutPosition {
    float distance;                 /* 0x0 */
    float height;                   /* 0x4 */
    float lookUp;                   /* 0x8 */
} CutPosition;

typedef struct StealthTakeDownConfig {
    char pad_00[0x8];
    CutPosition cuts[2];            /* 0x08 */
} StealthTakeDownConfig;

typedef struct StealthTakeDownData {
    char pad_00[0x1C];
    const CutPosition *cut;         /* 0x1C */
    float azimuth;                  /* 0x20 */
} StealthTakeDownData;

typedef struct PLAYER {
    char pad_00[0x20];
    float forwardX;                 /* 0x020 */
    float forwardY;                 /* 0x024 */
    float forwardZ;                 /* 0x028 */
    char pad_2C[0x264 - 0x2C];
    unsigned int flags;             /* 0x264 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    StealthTakeDownData *data;      /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct StealthTakeDown {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x4];
    const StealthTakeDownConfig *config; /* 0x0C */
} StealthTakeDown;

extern const float D_L01_002AE978[];
extern float atan2f(float y, float x);
extern float floorf(float x);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern int CAMDRIVER_ValidateCutPosition__Fffff(float distance, float height, float azimuth, float elevation);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float time, int blend);

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / 6.28318531f) + 0.5f) * 6.28318531f;
}

static __inline__ void SetCut(StealthTakeDownData *data, const CutPosition *cut, float azimuth)
{
    data->cut = cut;
    data->azimuth = azimuth;
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(azimuth, 100, 1.0f, 3);
}

void SetupCamera__15StealthTakeDown(StealthTakeDown *self)
{
    StealthTakeDownData *data = self->machine->data;
    PLAYER *player;
    float base;
    unsigned int i;

    data->cut = 0;
    player = self->machine->player;
    base = atan2f(-player->forwardZ, -player->forwardX);
    player->flags |= 0x10;
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
    for (i = 0; i < 3; i++) {
        float offset = D_L01_002AE978[i];

        const CutPosition *cut = self->config->cuts;
        const CutPosition *end = cut + 2;

        for (; cut != end; cut++) {
            float azimuth = WrapAngle(base + offset);

            if (CAMDRIVER_ValidateCutPosition__Fffff(cut->distance, cut->height, azimuth, 0.0f)) {
                SetCut(data, cut, azimuth);
                return;
            }
            azimuth = WrapAngle(base - offset);
            if (CAMDRIVER_ValidateCutPosition__Fffff(cut->distance, cut->height, azimuth, 0.0f)) {
                SetCut(data, cut, azimuth);
                return;
            }
        }
    }
}

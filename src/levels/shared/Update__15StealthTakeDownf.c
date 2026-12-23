/* Update__15StealthTakeDownf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the takedown: moves the camera to the chosen cut, updates the button prompts
 * and both animations, and fails the takedown or hurts the player when it is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ANIM_Mixer {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} ANIM_Mixer;

struct Moby;

typedef struct MobyType {
    char pad_00[0x1C];
    int (*update)(struct Moby *self, float dt); /* 0x1C */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x4];
    ANIM_Mixer *mixer;              /* 0x48 */
} Moby;

typedef struct CutPosition {
    float distance;                 /* 0x0 */
    float height;                   /* 0x4 */
    float lookUp;                   /* 0x8 */
} CutPosition;

typedef struct ButtonConfig {
    float start;                    /* 0x0 */
    float end;                      /* 0x4 */
} ButtonConfig;

typedef struct StealthTakeDownConfig {
    ButtonConfig button;            /* 0x00 */
    CutPosition cuts[2];            /* 0x08 */
    char pad_20[0x8];
    float animSpeed;                /* 0x28 */
    float hitTimes[3];              /* 0x2C */
} StealthTakeDownConfig;

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    char pad_0A[0x6];
} StealthTakeDownButtonData;

typedef struct StealthTakeDownData {
    char pad_00[0xC];
    StealthTakeDownButtonData button; /* 0x0C */
    const CutPosition *cut;         /* 0x1C */
    float azimuth;                  /* 0x20 */
    char pad_24[0x4];
    float failTime;                 /* 0x28 */
    unsigned char failing;          /* 0x2C */
} StealthTakeDownData;

typedef struct PLAYER {
    char pad_00[0x20];
    float forwardX;                 /* 0x020 */
    float forwardY;                 /* 0x024 */
    float forwardZ;                 /* 0x028 */
    char pad_2C[0x260 - 0x2C];
    Moby *moby;                     /* 0x260 */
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
    Moby *target;                   /* 0x10 */
} StealthTakeDown;

extern unsigned char D_L01_0026CC30;
extern unsigned char g_player_inPrimaryUpdate;
extern float atan2f(float y, float x);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_DrawCutPositionTests__Fv(void);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float time, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int priority, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int priority, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float time, int blend);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *button, float time, const ButtonConfig *config);
extern void MOBY_AnimEventCallback__FP13GDE_AnimEventPv(void *event, void *moby);
extern void ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(ANIM_Mixer *mixer, float dt,
    void (*callback)(void *event, void *moby), void *moby);
extern void DoFailureStuff__15StealthTakeDown(StealthTakeDown *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void PLAYER_SetInvulnerbilityTimer__FP6PLAYERf(PLAYER *player, float time);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player,
    float amount, int type, int strength, const void *pos, const void *dir, Moby *moby, int flag);

void Update__15StealthTakeDownf(StealthTakeDown *self, float dt)
{
    PLAYER *player = self->machine->player;
    StealthTakeDownData *data;
    const CutPosition *cut;
    float time;

    player->flags |= 0x12;
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
    if (D_L01_0026CC30) {
        CAMDRIVER_DrawCutPositionTests__Fv();
    }
    data = self->machine->data;
    cut = data->cut;
    if (cut != 0) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(cut->distance, 100, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(cut->height, 100, 1.0f, 3);
        CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, 3);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(cut->lookUp, 100, 1.0f, 3);
    }
    time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
    if (g_player_inPrimaryUpdate) {
        float step = dt + dt;

        StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(
            &data->button, time, &self->config->button);
        self->target->type->update(self->target, step);
        ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(self->target->mixer, step,
            MOBY_AnimEventCallback__FP13GDE_AnimEventPv, self->target);
    }
    if (data->failing && data->failTime <= time) {
        DoFailureStuff__15StealthTakeDown(self);
    } else if (time > self->config->button.end) {
        player->moby->mixer->speed = self->config->animSpeed;
        self->target->mixer->speed = self->config->animSpeed;
        if (data->button.current < 4
            && (data->button.current == 0 || time >= self->config->hitTimes[data->button.current - 1])) {
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(atan2f(-player->forwardZ, -player->forwardX), 10, 1.0f, 3);
            data->button.failed = 1;
            SetActiveState__12StateMachineP5State(self->machine, 0);
            PLAYER_SetInvulnerbilityTimer__FP6PLAYERf(player, 0.0f);
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, 0.0f, 2, 3,
                &self->target->pos, 0, 0, 0);
        }
    }
}

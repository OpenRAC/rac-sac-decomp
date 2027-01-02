/* ButtonWallMounted_Update__FP4Mobyf -- 868 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prompts for the button when Clank faces it unseen, places him and plays the
 * push, then marks the button as pushed and gives the camera and control back.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x10];
    float speed; /* 0x10 */
} MobyAnim;

typedef struct Moby Moby;

typedef struct {
    void *trigger;            /* 0x00 */
    unsigned char checkAlert; /* 0x04 */
    Moby *alert;              /* 0x08 */
} ButtonParams;

typedef struct {
    int pushed;        /* 0x00 */
    VEC4 pushLocation; /* 0x04 */
} ButtonState;

struct Moby {
    VEC4 matrix[4];       /* 0x00 */
    char pad_40[5];
    unsigned char mode;   /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;       /* 0x48 */
    char pad_4C[8];
    ButtonParams *params; /* 0x54 */
    ButtonState *state;   /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;   /* 0x6C */
};

typedef struct {
    int current;
} StateMachine;

typedef struct {
    char pad_00[0x20];
    VEC4 direction;      /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[0x208];
    char surface[0x18];  /* 0x248 */
    Moby *moby;          /* 0x260 */
    char pad_264[0x158];
    int anim;            /* 0x3BC */
    char pad_3C0[0x6F4];
    StateMachine states; /* 0xAB4 */
    char pad_AB8[0x200];
    int stateScripted;   /* 0xCB8 */
} PLAYER;

extern struct {
    PLAYER *player;
} g_pActivePlayer;
extern float D_L29_002EBFC4;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern char *GetStr__Fi(int id);
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *moby, VEC4 *point);
extern int CLANK_IsTakingDownAnyEnemy__FPC6PLAYER(const PLAYER *player);
extern int ButtonWallMounted_AreEnemiesInPushTrigger__FP4Moby(Moby *self);
extern void HUD_PromptShow__FiPcN21i(int kind, char *text, char *a, char *b, int c);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, void *surface,
    const VEC4 *from, float bottom, int mask, int flags);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);
extern void PLAYER_SetDirection__FPC4VEC3P6PLAYER(const VEC4 *direction, PLAYER *player);
extern void ButtonWallMounted_ForceButtonCamera__FP4MobyPC4VEC3(Moby *self, const VEC4 *direction);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float atan2f(float y, float x);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void ButtonWallMounted_Update__FP4Mobyf(Moby *self, float dt)
{
    switch (self->mode) {
    case 0: {
        ButtonParams *params = self->params;
        ButtonState *state = self->state;

        if (params->trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.player->pos)) {
            char *text = GetStr__Fi(0x7B0);

            if (Dot(&g_pActivePlayer.player->direction, &self->matrix[2]) < -0.1f) {
                if (!(params->checkAlert && Alert_CheckAlerted__FP4MobyP4VEC3(params->alert, 0))
                    && !(unsigned char)CLANK_IsTakingDownAnyEnemy__FPC6PLAYER(g_pActivePlayer.player)
                    && !ButtonWallMounted_AreEnemiesInPushTrigger__FP4Moby(self)) {
                    HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
                }
                if (HUD_PromptGetLastInput__FPCc(text) == 1) {
                    PLAYER *player;
                    VEC4 position;
                    VEC4 direction;
                    float ground;

                    CONTROLLER_SetActiveContext__FUi(0x400);
                    player = g_pActivePlayer.player;
                    SetActiveState__12StateMachineP5State(&player->states, &player->stateScripted);
                    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&position, self->matrix, &state->pushLocation);
                    Negate(&direction, &self->matrix[2]);
                    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                            &ground, player->surface, &position, position.y - D_L29_002EBFC4, 0x78, 0)) {
                        position.y -= ground;
                    }
                    PLAYER_SetPosition__FPC4VEC3(&position);
                    PLAYER_SetDirection__FPC4VEC3P6PLAYER(&direction, player);
                    ButtonWallMounted_ForceButtonCamera__FP4MobyPC4VEC3(self, &player->direction);
                    MOBY_SetEnemyCanUpdate__Fb(0);
                    player->anim = 0x6D;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x6D, 0.2f, 0, 1, 0.0f);
                    player->moby->anim->speed = 1.0f;
                    self->mode = 1;
                }
            }
        }
        break;
    }
    case 1: {
        PLAYER *player = g_pActivePlayer.player;
        int done = MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 0);

        ButtonWallMounted_ForceButtonCamera__FP4MobyPC4VEC3(self, &player->direction);
        if (done) {
            float time = 0.25f;
            float azimuth;

            self->mode = 2;
            self->state->pushed = 1;
            azimuth = atan2f(-player->direction.z, -player->direction.x);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(4.0f, 500, time, 0);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(azimuth, 500, time, 0);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.8f, 500, time, 0);
            self->color = 0xFF00FF00;
        }
        break;
    }
    case 3: {
        PLAYER *player = g_pActivePlayer.player;

        CONTROLLER_SetActiveContext__FUi(2);
        self->mode = 4;
        SetActiveState__12StateMachineP5State(&player->states, 0);
        MOBY_SetEnemyCanUpdate__Fb(1);
        break;
    }
    }
}

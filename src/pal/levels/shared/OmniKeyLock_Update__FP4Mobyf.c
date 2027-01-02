/* OmniKeyLock_Update__FP4Mobyf -- 1084 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the OmniKey lock's state machine: offers the prompt to the player who
 * hangs below the lock, follows the minigame and its result, waits for the
 * linked mobys and puts the key away again.
 */

typedef struct { float x, y, z, w; } VEC4;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct EnemySlot {
    int active;                             /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyGroup {
    EnemySlot slots[12];                    /* 0x00 */
} EnemyGroup;

typedef struct EnemyGroupMoby {
    char pad_00[0x58];
    EnemyGroup *group;                      /* 0x58 */
} EnemyGroupMoby;

typedef struct LockParams {
    struct Moby *controller;                /* 0x00 */
    int field_04;                           /* 0x04 */
    struct Moby *cameraTarget;              /* 0x08 */
    struct Moby *door;                      /* 0x0C */
    int doorMode;                           /* 0x10 */
    EnemyGroupMoby *enemies;                /* 0x14 */
} LockParams;

typedef struct LockState {
    char pad_00[8];
    struct Moby *key;                       /* 0x08 */
    unsigned char unlocked;                 /* 0x0C */
    char pad_0D[3];
    int effect[1];                          /* 0x10 */
} LockState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 up;                                /* 0x20 */
    char pad_30[0x15];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    LockParams *params;                     /* 0x54 */
    LockState *state;                       /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 up;                                /* 0x020 */
    char pad_030[0x1FC];
    Moby *ground;                           /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10F];
    unsigned char field_373;                /* 0x373 */
} PLAYER;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char locksSolved;              /* 0x08 */
    char pad_09[3];
    unsigned char lockTimer;                /* 0x0C */
    char pad_0D[3];
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern unsigned char D_L04_0028AAC8;
extern const SoundHandle D_L04_003D1508;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDying__FP6PLAYER(PLAYER *player);
extern int Alert_IsPlayerEngaged__Fv(void);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int kind, char *a, char *b, char *c, int d);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void OmniKeyLock_ChangeState__FP4MobyUi(Moby *self, unsigned int state);
extern void OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(Moby *self, const VEC4 *up, int flag);
extern void OmniKeyLock_UpdateLockColor__FP4Moby(Moby *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int system);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);
extern int DetachEffect__14EffectCallbackP4Moby(void *effect, Moby *moby);

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int CountActive(const EnemyGroup *group)
{
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (group->slots[i].active) {
            count++;
        }
    }
    return count;
}

void OmniKeyLock_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    LockParams *params = self->params;
    LockState *state = self->state;

    switch (self->mode) {
    case 0:
        if (GADGET_PlayerHasGadget__FUi(0x21) && player->ground == self
            && CLANK_IsOnGround__FP6PLAYER(player)
            && Dot(&player->up, &self->up) < -0.1f
            && !CLANK_IsDying__FP6PLAYER(g_pActivePlayer)) {
            if ((D_L04_0028AAC8 || !Alert_IsPlayerEngaged__Fv())
                && (params->enemies == 0 || CountActive(params->enemies->group) == 0)) {
                char *text = GetStr__Fi(0x7BC);

                HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
                if (HUD_PromptGetLastInput__FPCc(text) == 1) {
                    OmniKeyLock_ChangeState__FP4MobyUi(self, 1);
                }
            } else {
                HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7BB), 0, 0, 0);
            }
        }
        break;
    case 1:
        OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(self, &player->up, 1);
        player->field_373 = 1;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            OmniKeyLock_ChangeState__FP4MobyUi(self, 2);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003D1508, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    case 2:
        OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(self, &player->up, 1);
        if (params->controller->mode == 2) {
            if (!state->unlocked && params->cameraTarget) {
                OmniKeyLock_ChangeState__FP4MobyUi(self, 3);
            } else if (!state->unlocked && params->door) {
                OmniKeyLock_ChangeState__FP4MobyUi(self, 4);
            } else {
                OmniKeyLock_ChangeState__FP4MobyUi(self, 5);
            }
            state->unlocked = 1;
            OmniKeyLock_UpdateLockColor__FP4Moby(self);
            if (G_levelId == 29 && (g_skillPointTempData.lockTimer > 0 && g_skillPointTempData.lockTimer < 64)) {
                g_skillPointTempData.locksSolved++;
            }
        } else if (params->controller->mode == 3) {
            OmniKeyLock_ChangeState__FP4MobyUi(self, 5);
            if (G_levelId == 29 && (g_skillPointTempData.lockTimer > 0 && g_skillPointTempData.lockTimer < 64)) {
                g_skillPointTempData.lockTimer = 128;
            }
        }
        break;
    case 4:
        player->field_373 = 1;
        if (params->door->mode == params->doorMode) {
            OmniKeyLock_ChangeState__FP4MobyUi(self, 5);
        }
        break;
    case 3:
        player->field_373 = 1;
        self->timer += dt;
        if (self->timer > 2.5f) {
            self->timer = 0.0f;
            CAMERA_PopSystemUpdate__F14CameraSystemID(0);
            OmniKeyLock_ChangeState__FP4MobyUi(self, 5);
        }
        break;
    case 5:
        OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(self, &player->up, 1);
        player->field_373 = 1;
        if (state->key != 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(state->key, 1)) {
            MOBY_DestroyMobyCompletely__FP4Mobyb(state->key, 1);
            state->key = 0;
            DetachEffect__14EffectCallbackP4Moby(state->effect, player->moby);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            OmniKeyLock_ChangeState__FP4MobyUi(self, 6);
        }
        break;
    case 6:
        if (!state->unlocked) {
            OmniKeyLock_ChangeState__FP4MobyUi(self, 0);
        }
        break;
    }
}

/* TimedButtonController_Update__FP4Mobyf -- 1632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the rhythm game from the start of the song to the end of the result
 * animation: moves the player and the camera along, checks the inputs and
 * reports the result.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct SectionInfo {
    unsigned int introAnim; /* 0x00 */
    char pad_04[0x8];
    unsigned int loseAnim; /* 0x0C */
    unsigned int winAnim; /* 0x10 */
    int firstBeat; /* 0x14 */
    float damage; /* 0x18 */
} SectionInfo;

typedef struct TimedButtonParams {
    MATRIX4 *camera; /* 0x00 */
    int song; /* 0x04 */
    unsigned char cameraFollows; /* 0x08 */
    unsigned char stopsSong; /* 0x09 */
    unsigned char movesInIntro; /* 0x0A */
    unsigned char stopsMoveAtEnd; /* 0x0B */
    unsigned char movesAtEnd; /* 0x0C */
    unsigned char keepsPlayerState; /* 0x0D */
    unsigned char keepsEndAnim; /* 0x0E */
    unsigned char damagesPlayer; /* 0x0F */
    unsigned char waitsForInputs; /* 0x10 */
} TimedButtonParams;

struct Moby;

typedef struct TimedButtonState {
    const SectionInfo *section; /* 0x00 */
    void (*finished)(struct Moby *self, struct Moby *owner, int result, float beat); /* 0x04 */
    struct Moby *owner; /* 0x08 */
    int result; /* 0x0C */
    char pad_10[0xC];
    unsigned char inputsPending; /* 0x1C */
} TimedButtonState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    TimedButtonParams *params; /* 0x54 */
    TimedButtonState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
    char pad_264[0x10];
    float health; /* 0x274 */
    float maxHealth; /* 0x278 */
    char pad_27C[0x838];
    StateMachine states; /* 0xAB4 */
    char pad_CB8[0x31C];
    unsigned char unk_FD4; /* 0xFD4 */
    char pad_FD5[0x3];
    int idleAnim; /* 0xFD8 */
    char pad_FDC[0x178];
    char animTranslator[0x4]; /* 0x1154 */
} PLAYER;

struct State;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern int G_levelId;
extern unsigned char g_skillPointTempData[];
extern void *D_L02_0021239C;

extern float sqrtf(float x);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern int SNDSTREAM_IsPlaying__FP19SoundStreamInstance(void *instance);
extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(void *instance);
extern void AnimTranslator_Start__FP14AnimTranslatorb(void *translator, int restart);
extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *moby, int flag);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int id);
extern float TimedButtonController_GetBeatValue__Fv(void);
extern void TimedButtonController_StartIntro__FP4Moby(Moby *moby);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern void TimedButtonController_BeginMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(Moby *moby, const SectionInfo *section, float beat);
extern int TimedButtonController_UpdateMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(Moby *moby, const SectionInfo *section, float beat);
extern void TimedButtonController_HandleInput__FP4Mobyf(Moby *moby, float beat);
extern void TimedButtonController_Draw__FP4Mobyf(Moby *moby, float beat);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

/* Keeps the camera of a section on the player. */
static __inline__ void AimCamera(const TimedButtonParams *params, const PLAYER *player)
{
    if (params->cameraFollows && params->camera != 0) {
        LookAt(params->camera, &player->matrix.pos, &G_UpVector);
    }
}

/* Marks a running skill point as failed. */
static __inline__ void FailSkillPoint(int index)
{
    if (g_skillPointTempData[index] > 0 && g_skillPointTempData[index] < 64) {
        g_skillPointTempData[index] = 0x80;
    }
}

void TimedButtonController_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    TimedButtonState *state = self->state;
    PLAYER *player;
    TimedButtonParams *params;
    const SectionInfo *section;
    float beat;

    if (self->mode == 0 || self->mode == 6) {
        return;
    }
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
    player = g_pActivePlayer;
    beat = TimedButtonController_GetBeatValue__Fv();
    params = self->params;
    section = state->section;
    switch (self->mode) {
    case 1:
        if (SNDSTREAM_IsPlaying__FP19SoundStreamInstance(D_L02_0021239C)) {
            TimedButtonController_StartIntro__FP4Moby(self);
        }
        break;

    case 2:
        if (section->firstBeat <= beat) {
            if (params->waitsForInputs) {
                self->mode = 3;
            } else {
                self->mode = 4;
                TimedButtonController_BeginMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(self, section, beat);
            }
        }
        AimCamera(params, player);
        break;

    case 3:
        if (TimedButtonController_InputSequenceFinished__FP4Moby(self) && !state->inputsPending) {
            self->mode = 4;
            TimedButtonController_BeginMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(self, section, beat);
        }
        break;

    case 4:
        if (TimedButtonController_UpdateMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof(self, section, beat)
            && TimedButtonController_InputSequenceFinished__FP4Moby(self)) {
            self->mode = 5;
            if (params->stopsMoveAtEnd) {
                AnimTranslator_Stop__FP14AnimTranslator(player->animTranslator);
            }
            if (params->movesAtEnd) {
                AnimTranslator_Start__FP14AnimTranslatorb(player->animTranslator, 1);
            }
            if (state->result == 0) {
                if (!params->keepsPlayerState) {
                    if (G_levelId == 2 && section->loseAnim == 74) {
                        MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 74, 0.0f);
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, section->loseAnim, 0.15f, 0, 1, 0.0f);
                    }
                    if (params->keepsEndAnim) {
                        player->idleAnim = MOBY_GetMobyAnim__FPC4Moby(player->moby);
                        player->unk_FD4 = 0;
                    }
                }
            } else {
                if (!params->keepsPlayerState) {
                    if (G_levelId == 2 && section->winAnim == 75) {
                        MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 75, 0.0f);
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, section->winAnim, 0.15f, 0, 1, 0.0f);
                    }
                    if (params->keepsEndAnim) {
                        player->idleAnim = MOBY_GetMobyAnim__FPC4Moby(player->moby);
                        player->unk_FD4 = 0;
                    }
                }
                if (params->damagesPlayer) {
                    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
                        player, player->maxHealth * section->damage, 0, 0, &self->matrix.pos, 0, self, 0);
                }
            }
        }
        AimCamera(params, player);
        break;

    case 5:
        if (!IsPlayerDead() && MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            if (TimedButtonController_DidPlayerSucceed__FP4Moby(self) == 1 && G_levelId == 2) {
                FailSkillPoint(12);
            }
            if (params->movesAtEnd) {
                AnimTranslator_Stop__FP14AnimTranslator(player->animTranslator);
            }
            if (!params->keepsPlayerState) {
                SetActiveState__12StateMachineP5State(&player->states, 0);
            }
            self->mode = 6;
            self->flags |= 0x10;
            CONTROLLER_SetActiveContext__FUi(2);
            if (params->camera != 0) {
                CAMERA_PopSystemUpdate__F14CameraSystemID(0);
            }
            if (state->finished != 0) {
                state->finished(self, state->owner, state->result, beat + 0.5f);
            }
            if (params->stopsSong) {
                SNDSTREAM_StopInstance__FP19SoundStreamInstance(D_L02_0021239C);
                D_L02_0021239C = 0;
            }
            return;
        }
        break;
    }
    TimedButtonController_HandleInput__FP4Mobyf(self, beat);
    TimedButtonController_Draw__FP4Mobyf(self, beat);
}

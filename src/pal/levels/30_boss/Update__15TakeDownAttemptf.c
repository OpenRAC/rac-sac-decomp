/* Update__15TakeDownAttemptf -- 1188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the takedown attempt: checks the button prompt, moves Klunk forward,
 * and after a complete sequence sends the player along a parabola onto him
 * and back, with the matching animations.
 *
 * The direction to Klunk is cleared as a whole before its x and z are set; the
 * retail code does the same.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct ButtonConfig {
    float start;                    /* 0x0 */
    float end;                      /* 0x4 */
} ButtonConfig;

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    char pad_0A[6];
} StealthTakeDownButtonData;

typedef struct MU_ParabolaConfig {
    int unk_00;                     /* 0x00 */
    VEC3 start;                     /* 0x04 */
    char pad_10[0x3C];
} MU_ParabolaConfig;

typedef struct TakeDownAttemptData {
    StealthTakeDownButtonData buttons;  /* 0x00 */
    MU_ParabolaConfig parabola;         /* 0x10 */
    float duration;                     /* 0x5C */
    unsigned char jumping;              /* 0x60 */
    float delay;                        /* 0x64 */
} TakeDownAttemptData;

typedef struct KlunkState {
    char pad_00[0x7C];
    int anim;                       /* 0x7C */
} KlunkState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    KlunkState *state;              /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownAttemptData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

typedef struct PLAYER {
    VEC4 right;                     /* 0x000 */
    VEC4 up;                        /* 0x010 */
    VEC4 forward;                   /* 0x020 */
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern ButtonConfig D_L30_00298C38;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *buttons, float time, const ButtonConfig *config);
extern void Klunk_Moved__FP4Moby(Moby *moby);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(void *matrix, float angle);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);
extern int MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(
    MU_ParabolaConfig *config, const VEC3 *start, const VEC3 *end, float time, float gravity);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *direction)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m->row[0], (VEC3 *)&m->row[1], direction);
}

static __inline__ void SetForward(MATRIX4 *m, const VEC3 *direction)
{
    CopyVector((VEC3 *)&m->row[2], direction);
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void FaceMoby(const Moby *moby)
{
    VEC3 direction = { 0.0f };
    MATRIX4 matrix;

    direction.x = moby->pos.x - g_pActivePlayer->pos.x;
    direction.z = moby->pos.z - g_pActivePlayer->pos.z;
    LookAlong(&matrix, &direction);
    SetForward(&matrix, &direction);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
}

static __inline__ void SetKlunkAnim(Moby *moby, int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void SetPlayerAnim(PLAYER *player, int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

void Update__15TakeDownAttemptf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    TakeDownAttemptData *data = self->machine->data;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    PLAYER *player = g_pActivePlayer;

    data->delay -= 1.0f;
    if (data->delay > 0.0f)
        return;

    moby->flags &= ~0x800;
    StealthTakeDownButtonData_Update__FP25StealthTakeDownButtonDatafPCQ221StealthTakeDownConfig12ButtonConfig(
        &data->buttons, time, &D_L30_00298C38);
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 5) {
        AddScaled(&moby->pos, &moby->pos, (VEC3 *)&moby->forward, 1.68f * (1.0f / 25.0f));
        Klunk_Moved__FP4Moby(moby);
    }

    if (data->jumping) {
        FaceMoby(moby);
        PLAYER_SetPosition__FPC4VEC3(&data->parabola.start);

        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0x7A) {
            if (time <= data->duration + dt) {
                PLAYER_SetPosition__FPC4VEC3(MU_Parabola__FP17MU_ParabolaConfigf(&data->parabola, time));
                if (time >= data->duration - dt)
                    SetPlayerAnim(player, 3, 0.15f);
            } else if (time <= data->duration * 2.0f) {
                PLAYER_SetPosition__FPC4VEC3(
                    MU_Parabola__FP17MU_ParabolaConfigf(&data->parabola, data->duration * 2.0f - time));
                if (time >= data->duration * 2.0f - dt - 0.3f && MOBY_GetMobyAnim__FPC4Moby(player->moby) == 3)
                    SetPlayerAnim(player, 0x28, 0.15f);
                if (MOBY_GetMobyAnim__FPC4Moby(player->moby) == 0x28) {
                    float playerTime = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

                    if (playerTime >= MOBY_GetMobyAnimDuration__FPC4MobyUi(player->moby, MOBY_GetMobyAnim__FPC4Moby(moby)))
                        SetPlayerAnim(player, 0, 0.15f);
                }
            }
        } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == 5) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(moby) < 0.233333334f)
                VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(moby, 3.14159265f / (0.23333333f * 25.0f));
        }
    } else if (time > D_L30_00298C38.end && data->buttons.current == 4) {
        if (player->anim != 0x25) {
            float duration = 0.8f;
            VEC3 start;
            VEC3 end;

            SetPlayerAnim(player, 0x25, 0.15f);
            SetKlunkAnim(moby, 0x7A, 0.125f);
            CopyVector(&start, &g_pActivePlayer->pos);
            AddScaled(&end, &start, (VEC3 *)&player->right, 2.0f);
            MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(&data->parabola, &start, &end, duration, -10.0f);
            data->duration = duration;
            data->jumping = 1;
        }
    }
}

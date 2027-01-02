/* ElectricFloorSwitch_Update__FP4Mobyf -- 688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs an electric floor switch: offers the push prompt to a player standing on
 * it, finishes the push, scrolls its lightning and shocks whoever is inside.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SwitchParams {
    const void *trigger;            /* 0x00 */
} SwitchParams;

typedef struct SwitchState {
    char pad_00[8];
    unsigned int sound;             /* 0x08 */
    char pad_0C[0x20];
    float scrollU;                  /* 0x2C */
    float scrollV;                  /* 0x30 */
} SwitchState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SwitchParams *params;           /* 0x54 */
    SwitchState *state;             /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 up;                        /* 0x020 */
    char pad_02C[4];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x1F0];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    int machine;                    /* 0xAB4 */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern const SOUND_ASSET_HANDLE D_L29_003C1158;

extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int button, char *text, char *text2, char *text3, int flags);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void ElectricFloorSwitch_Push__FP4Moby(Moby *moby);
extern void ElectricFloorSwitch_DefaultCamera__FP4MobyPC4VEC3b(Moby *moby, const VEC3 *up, int on);
extern void ElectricFloorSwitch_TurnOff__FP4Moby(Moby *moby);
extern void ElectricFloorSwitch_Draw__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance,
    unsigned char priority, int flag);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard,
    unsigned int level, int replay);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction,
    Moby *source, int flag);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Brings a value that left the range by less than its length back into it
 * and returns it. */
static __inline__ float Wrap(float *value, float min, float max)
{
    float current = *value;

    if (current < min)
        current = *value = max - (min - current);
    else if (current > max)
        current = *value = current - max + min;
    return current;
}

void ElectricFloorSwitch_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    SwitchState *state = self->state;
    SwitchParams *params = self->params;

    if (self->mode != 2) {
        if (self->mode == 0) {
            if (player->ground == self && CLANK_IsOnGround__FP6PLAYER(player)
                && Dot(&player->up, &self->up) < -0.1f) {
                char *text = GetStr__Fi(0x7B0);

                HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
                if (HUD_PromptGetLastInput__FPCc(text) == 1)
                    ElectricFloorSwitch_Push__FP4Moby(self);
            }
        } else {
            const VEC3 *up = &player->up;

            ElectricFloorSwitch_DefaultCamera__FP4MobyPC4VEC3b(self, up, 1);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                SetActiveState__12StateMachineP5State(&player->machine, 0);
                ElectricFloorSwitch_DefaultCamera__FP4MobyPC4VEC3b(self, up, 0);
                ElectricFloorSwitch_TurnOff__FP4Moby(self);
            }
        }
        if (!SOUND_IsHandleValid__FUi(state->sound))
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L29_003C1158, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->scrollU += -4.4f / 50.0f;
        state->scrollV += 0.0f;
        Wrap(&state->scrollU, 0.0f, 1.0f);
        Wrap(&state->scrollV, 0.0f, 1.0f);
        ElectricFloorSwitch_Draw__FP4Moby(self);
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->pos)
            && CLANK_IsOnGround__FP6PLAYER(player)) {
            float damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                0, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
                player, damage, 0, 2, &self->pos, 0, self, 0);
        }
    }
}

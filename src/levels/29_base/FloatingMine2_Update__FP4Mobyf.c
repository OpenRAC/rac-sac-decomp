/* FloatingMine2_Update__FP4Mobyf -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the player is inside its trigger the mine bobs and searches with its
 * flashlight. Once it has seen the player it flashes, and after three seconds it
 * explodes and cracks the leak.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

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

typedef struct SpringCoef {
    float posFromPos;               /* 0x00 */
    float posFromVel;               /* 0x04 */
    float velFromPos;               /* 0x08 */
    float velFromVel;               /* 0x0C */
} SpringCoef;

typedef struct FlashlightParams FlashlightParams;

typedef struct PlayerRef {
    Moby *value;                    /* 0x00 */
} PlayerRef;

typedef struct SkillPointTempData {
    char pad_00[0xE];
    unsigned char unk_0E;           /* 0x0E */
} SkillPointTempData;

extern PlayerRef g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern int G_invalidSoundHandle;
extern SpringCoef D_L29_003C6B28;
extern const FlashlightParams D_L29_0027E3B0;
extern const char D_L29_002BBC28[];
extern SOUND_ASSET_HANDLE D_L29_003C1228;
extern SOUND_ASSET_HANDLE D_L29_003C1230;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void FloatingMine2_UpdateFlashlight__FP4Moby(Moby *self);
extern int FloatingMine2_CanSeePlayer__FP4MobyPC16FlashlightParams(Moby *self, const FlashlightParams *params);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(Moby *moby, unsigned int color, int speed, int loop);
extern void MobyColor_StopFlash__FP4Moby(Moby *moby);
extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                 float volume, float pitch, int follow,
                                                                 float distance, unsigned char priority, int flag);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void Flashlight_SetColor__FP10FlashlightUi(Flashlight *light, unsigned int color);
extern void Flashlight_Destroy__FP10Flashlight(Flashlight *light);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int effect, const VEC3 *pos);
extern void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *pos, float inner, float outer, float strength,
                                                 float frequency, float decay);
extern void TubeLeak_Crack__FP4Moby(Moby *leak);

#define SHOW_HELP(text, priority) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, priority, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ void UpdateSpring(float *pos, float *vel, const SpringCoef *coef)
{
    float newPos = coef->posFromPos * *pos + coef->posFromVel * *vel;
    float newVel = coef->velFromPos * *pos + coef->velFromVel * *vel;

    *pos = newPos;
    *vel = newVel;
}

void FloatingMine2_Update__FP4Mobyf(Moby *self, float dt)
{
    FloatingMine2Params *params = self->params;
    FloatingMine2State *state = self->state;

    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer.value->pos))
        return;
    self->timer -= dt;
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    switch (self->mode) {
    case 0:
        UpdateSpring(&state->bobOffset, &state->bobSpeed, &D_L29_003C6B28);
        self->pos.y = state->baseHeight + state->bobOffset;
        FloatingMine2_UpdateFlashlight__FP4Moby(self);
        if (FloatingMine2_CanSeePlayer__FP4MobyPC16FlashlightParams(self, &D_L29_0027E3B0)) {
            if (g_skillPointTempData.unk_0E != 0 && g_skillPointTempData.unk_0E < 0x40)
                g_skillPointTempData.unk_0E = 0x80;
            SHOW_HELP(D_L29_002BBC28, -0x184);
            MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 2, 1);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1228, 1.0f, 1.0f, 1,
                                                                                1.0f, 0, 0);
            self->mode = 1;
            self->timer = 3.0f;
            Flashlight_SetColor__FP10FlashlightUi(state->flashlight, 0xFF9090FF);
        }
        break;
    case 1:
        FloatingMine2_UpdateFlashlight__FP4Moby(self);
        if (self->timer <= 0.0f) {
            MobyColor_StopFlash__FP4Moby(self);
            if (state->hasFlashlight) {
                Flashlight_Destroy__FP10Flashlight(state->flashlight);
                state->hasFlashlight = 0;
            }
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                MOBY_StopSound__FUi(state->sound);
                state->sound = G_invalidSoundHandle;
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1230, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2F, &self->pos);
            CAMSHAKE_RadialImpulse__FPC4VEC3fffff(&self->pos, 64.0f, 576.0f, 150.0f, 12.0f, 15.0f);
            self->mode = 2;
            self->flags |= 0x20;
            self->timer = 5.0f;
            TubeLeak_Crack__FP4Moby(params->leak);
        }
        if (!MobyColor_IsFlashing__FP4Moby(self))
            MobyColor_Flash__FP4MobyUi15MobyFlashSpeedsb(self, 0xFF0000FF, 2, 1);
        break;
    case 2:
    default:
        break;
    }
}

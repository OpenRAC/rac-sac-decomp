/* Sharkaangler_Update__FP4Mobyf -- 800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the shark angler while the player is inside its active trigger: it
 * bobs until its flashlight finds the player, then rushes forward until it
 * reaches the attack trigger, bites, and gives up after four rushes.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Trigger Trigger;
typedef struct FlashlightParams FlashlightParams;

typedef struct {
    char pad_00[0x50];
    unsigned int attacks;       /* 0x50 */
    float bobSpeed;             /* 0x54 */
    float restHeight;           /* 0x58 */
    float bobOffset;            /* 0x5C */
} SharkaanglerState;

typedef struct {
    Trigger *attackTrigger;     /* 0x00 */
    Trigger *activeTrigger;     /* 0x04 */
} SharkaanglerParams;

typedef struct {
    char pad_00[0x20];
    VEC3 up;                    /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    SharkaanglerParams *params; /* 0x54 */
    SharkaanglerState *state;   /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    float offsetFromOffset;     /* 0x00 */
    float offsetFromSpeed;      /* 0x04 */
    float speedFromOffset;      /* 0x08 */
    float speedFromSpeed;       /* 0x0C */
} SpringCoefficients;

typedef struct {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    unsigned char unk_14;
} AudioEventParams;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_skillPointTempData[];
extern const FlashlightParams D_L29_0027F3F8;
extern const char D_L29_002BBC28[];
extern AudioEventParams D_L29_002C1D78;
extern SOUND_ASSET_HANDLE D_L29_003C4DD8;
extern SOUND_ASSET_HANDLE D_L29_003C4DE0;
extern SpringCoefficients D_L29_003C8258;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a4, float distance, unsigned char a6, int a7);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a0, float a1, float a2, float a3, const VEC3 *pos, unsigned int a5, int a6);
extern void CAMSHAKE_RadialImpulse__FPC4VEC3fffff(const VEC3 *pos, float a1, float a2, float a3, float a4, float a5);
extern void Sharkaangler_UpdateFlashlight__FP4Moby(Moby *self);
extern int Sharkaangler_CanSeePlayer__FP4MobyPC16FlashlightParams(Moby *self, const FlashlightParams *params);
extern void Sharkaangler_Moved__FP4Moby(Moby *self);

#define SHOW_HELP(text, id) do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); } while (0)

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

static __inline__ void MarkSpotted(unsigned char *data)
{
    if (data[0xE] >= 1 && data[0xE] <= 0x3F) {
        data[0xE] = 0x80;
    }
}

static __inline__ void UpdateSpring(float *offset, float *speed, const SpringCoefficients *c)
{
    float newOffset = c->offsetFromOffset * *offset + c->offsetFromSpeed * *speed;
    float newSpeed = c->speedFromOffset * *offset + c->speedFromSpeed * *speed;

    *offset = newOffset;
    *speed = newSpeed;
}

void Sharkaangler_Update__FP4Mobyf(Moby *self, float dt)
{
    SharkaanglerParams *params = self->params;
    SharkaanglerState *state = self->state;

    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->activeTrigger, &g_pActivePlayer->pos)) {
        return;
    }
    Sharkaangler_UpdateFlashlight__FP4Moby(self);
    switch (self->mode) {
    case 0:
        if (Sharkaangler_CanSeePlayer__FP4MobyPC16FlashlightParams(self, &D_L29_0027F3F8)) {
            MarkSpotted(g_skillPointTempData);
            SHOW_HELP(D_L29_002BBC28, -0x184);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->mode = 1;
        } else {
            UpdateSpring(&state->bobOffset, &state->bobSpeed, &D_L29_003C8258);
            self->pos.y = state->restHeight + state->bobOffset;
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4DE0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
            }
        }
        break;
    case 1:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->attackTrigger, &self->pos)) {
            AudioEvent_Create__FffffPC4VEC3Uib(D_L29_002C1D78.unk_00, D_L29_002C1D78.unk_04, D_L29_002C1D78.unk_08, D_L29_002C1D78.unk_0C,
                &self->pos, D_L29_002C1D78.unk_10, D_L29_002C1D78.unk_14);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4DD8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            CAMSHAKE_RadialImpulse__FPC4VEC3fffff(&self->pos, 64.0f, 400.0f, 60.0f, 6.0f, 10.0f);
        } else {
            AddScaled(&self->pos, &self->up, 5.0f * (1.0f / 25.0f));
            Sharkaangler_Moved__FP4Moby(self);
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            state->attacks++;
            if (state->attacks < 4) {
                self->mode = 1;
            } else {
                state->attacks = 3;
                self->mode = 0;
            }
        }
        break;
    }
}

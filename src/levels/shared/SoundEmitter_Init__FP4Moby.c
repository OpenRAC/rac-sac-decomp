/* SoundEmitter_Init__FP4Moby -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sound of an emitter and its trigger, optionally moves the emitter to
 * the trigger, and leaves it idle.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    void *type;             /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[0x34];
    VEC4 pos;               /* 0x34 */
} Trigger;

typedef struct {
    Trigger *trigger;
} TriggerLink;

typedef struct {
    unsigned int bank;          /* 0x00 */
    unsigned int sound;         /* 0x04 */
    TriggerLink link;           /* 0x08 */
    unsigned char atTrigger;    /* 0x0C */
} SoundEmitterParams;

typedef struct {
    SOUND_ASSET_HANDLE handle;  /* 0x00 */
    int unk_08;
} SoundEmitterState;

extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE *handle);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ int IsSoundMissing(const SOUND_ASSET_HANDLE *handle)
{
    SOUND_ASSET_HANDLE copy = *handle;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy) ^ 1;
}

int SoundEmitter_Init__FP4Moby(Moby *self)
{
    SoundEmitterParams *params = self->params;
    SoundEmitterState *state = self->state;
    unsigned char missing;

    LoadSound(&state->handle, params->bank, params->sound);
    missing = IsSoundMissing(&state->handle);
    if (missing) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link)) {
        return 0;
    }
    if (params->atTrigger) {
        self->pos = params->link.trigger->pos;
    }
    self->mode = 0;
    self->phase = 0;
    state->unk_08 = 0;
    return 1;
}

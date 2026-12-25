/* Init__5PunchPC11PunchConfigP5StateT2 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the punch state: finds the punch sound if it is not loaded yet, keeps
 * the configuration and the two following states and computes the distance that
 * the lunge covers.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct PunchConfig {
    char pad_00[0x0C];
    float reach;                        /* 0x0C */
    char pad_10[0x10];
    float lungeStart;                   /* 0x20 */
    float lungeEnd;                     /* 0x24 */
    float lungeSpeed;                   /* 0x28 */
} PunchConfig;

typedef struct State State;

typedef struct Punch {
    char pad_00[0x0C];
    const PunchConfig *config;          /* 0x0C */
    State *next;                        /* 0x10 */
    State *combo;                       /* 0x14 */
    float range;                        /* 0x18 */
} Punch;

extern SOUND_ASSET_HANDLE D_L01_003B0EE8;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE *handle);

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

void Init__5PunchPC11PunchConfigP5StateT2(Punch *self, const PunchConfig *config, State *next, State *combo)
{
    unsigned char missing = IsSoundMissing(&D_L01_003B0EE8);

    if (missing) {
        LoadSound(&D_L01_003B0EE8, 0xAA2CD93E, 0x723E99F1);
    }
    self->next = next;
    self->combo = combo;
    self->config = config;
    self->range = (config->lungeEnd - config->lungeStart) * config->lungeSpeed * 30.0f + config->reach;
}

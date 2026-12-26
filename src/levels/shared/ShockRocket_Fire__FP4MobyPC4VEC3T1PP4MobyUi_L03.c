/* ShockRocket_Fire__FP4MobyPC4VEC3T1PP4MobyUi -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a volley of shock rockets from the launcher with a muzzle flash, sharing
 * out up to four targets, and uses up the charge.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct PLAYER PLAYER;
typedef struct { char pad_00[0x48]; } FLASH_EmitterConfig;

typedef struct {
    float life;                         /* 0x00 */
    VEC3 pos;                           /* 0x04 */
    const FLASH_EmitterConfig *config;  /* 0x10 */
} FlashParticle;

typedef struct {
    PLAYER *player;       /* 0x00 */
    char pad_04[0x14];
    int unk_18;           /* 0x18 */
    char pad_1C[0xA8];
    float charge;         /* 0xC4 */
} ShockRocketState;

typedef struct {
    char pad_00[0x30];
    unsigned int id;      /* 0x30 */
} MobyType;

typedef struct {
    char pad_00[0x40];
    MobyType *type;            /* 0x40 */
    char pad_44[0x14];
    ShockRocketState *state;   /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x5C];
    unsigned int level;   /* 0x5C */
} GadgetData;

extern const float D_L03_002D8398[];
extern int D_L03_00296604;
extern FLASH_EmitterConfig D_L03_00296608;
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern Moby *ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff(PLAYER *player, const VEC3 *pos, const VEC3 *direction, unsigned short level, Moby *target, int flag, float power, float charge);
extern void ShockRocket_HasFired__FP4Moby(Moby *moby);

static __inline__ void EmitFlash(int system, const VEC3 *pos, const FLASH_EmitterConfig *config)
{
    int count;
    FlashParticle *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count) {
        flash->life = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

void ShockRocket_Fire__FP4MobyPC4VEC3T1PP4MobyUi(Moby *moby, const VEC3 *pos, const VEC3 *directions, Moby **targets, unsigned int count)
{
    if (moby->type->id == 0x6800B8FD) {
        ShockRocketState *state = moby->state;
        PLAYER *player = state->player;
        int fired = 0;
        unsigned int target = 0;
        GadgetData *data = GADGET_GetData__FUi(5);
        float power = (state->charge + 1.0f) * D_L03_002D8398[data->level];
        unsigned int i;

        EmitFlash(D_L03_00296604, pos, &D_L03_00296608);
        for (i = 0; i < count; i++) {
            if (ShockRocketShot_Spawn__FP6PLAYERPC4VEC3T1UsP4Mobybff(player, pos, &directions[i], data->level, targets[target], 0, power, state->charge))
                fired = 1;
            target++;
            if (target >= 4 || targets[target] == 0)
                target = 0;
        }
        if (fired)
            ShockRocket_HasFired__FP4Moby(moby);
        state->unk_18 = 0;
        state->charge = 0.0f;
    }
}

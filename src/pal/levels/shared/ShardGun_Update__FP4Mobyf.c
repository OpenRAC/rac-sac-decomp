/* ShardGun_Update__FP4Mobyf -- 1000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the shard gun: cools it down, then handles the trigger. With the
 * charge mod installed, holding the trigger loads shards that are fired
 * together on release; without it each press fires one shard.
 */

typedef struct {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
    unsigned int ammo;          /* 0x60 */
} GadgetData;

typedef struct {
    char pad_00[0x14];
    unsigned int buttons;       /* 0x14 */
} PlayerInput;

typedef struct {
    char pad_00[0x80];
    PlayerInput input;          /* 0x80 */
    char pad_98[0x1C8];
    unsigned long long flags;   /* 0x260 */
} PLAYER;

typedef struct {
    PLAYER *owner;              /* 0x00 */
    float charge;               /* 0x04 */
    float shardCharge;          /* 0x08 */
} ShardGunState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    ShardGunState *state;       /* 0x58 */
    char pad_5C[0x14];
    float cooldown;             /* 0x70 */
} Moby;

typedef struct {
    char pad_00[0x42];
    unsigned short unk_42;
} GlobalVars;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern GlobalVars *pGV;
extern float D_L03_002D8170[];
extern float D_L03_002D81B8[];
extern SOUND_ASSET_HANDLE D_L03_003DAAA0;
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a3, int a4, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a4, float distance, unsigned char a6, int a7);
extern void ShardGun_ChargeEffect__FP4Moby(Moby *self);
extern void ShardGun_StartFire__FP4Moby(Moby *self);

#define IS_FIRE_HELD(input) (((input)->buttons & 0x40) || (pGV->unk_42 != 0 && ((input)->buttons & 0x200)))

static __inline__ float *GetShardCharge(ShardGunState *state)
{
    return &state->shardCharge;
}

static __inline__ float GetMaxCharge(const GadgetData *gun)
{
    return gun->level + 2;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void ShardGun_Update__FP4Mobyf(Moby *self, float dt)
{
    ShardGunState *state = self->state;
    PLAYER *owner = state->owner;
    GadgetData *gun = GADGET_GetData__FUi(3);
    GadgetData *data;
    PlayerInput *input;

    if (MOBY_GetMobyAnim__FPC4Moby(self) == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->mode = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        }
    }
    self->cooldown -= 1.0f / 25.0f;
    if (self->cooldown < 0.0f) {
        self->cooldown = 0.0f;
    }
    if (self->cooldown > 0.0f) {
        return;
    }
    if (!(owner->flags & (1LL << 37))) {
        return;
    }
    if (self->mode != 0) {
        return;
    }
    input = &owner->input;
    data = GADGET_GetData__FUi(3);
    if (GADGET_IsModInstalled__FUiUi(3, 5)) {
        if (IS_FIRE_HELD(input)) {
            if (data->ammo != 0) {
                float max;

                state->charge += D_L03_002D81B8[gun->level] * (1.0f / 50.0f);
                *GetShardCharge(state) += D_L03_002D81B8[gun->level] * (1.0f / 50.0f);
                max = GetMaxCharge(gun);
                if (*GetShardCharge(state) >= 1.0f && state->charge < max) {
                    *GetShardCharge(state) = 0.0f;
                    data->ammo--;
                }
                state->charge = *Min(&state->charge, &max);
            } else if (state->charge <= 0.0f) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAAA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->cooldown = D_L03_002D8170[data->level] * 2.0f;
            }
            if (state->charge > 0.0f) {
                ShardGun_ChargeEffect__FP4Moby(self);
            }
            if (data->ammo != 0 && state->charge <= D_L03_002D81B8[gun->level] * (1.0f / 50.0f)) {
                data->ammo--;
            }
        } else if (state->charge != 0.0f) {
            ShardGun_StartFire__FP4Moby(self);
        }
    } else if (IS_FIRE_HELD(input)) {
        if (data->ammo != 0) {
            data->ammo--;
            ShardGun_StartFire__FP4Moby(self);
        } else {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAAA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->cooldown = D_L03_002D8170[data->level] * 2.0f;
        }
    }
}

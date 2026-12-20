/* ShardGun_Update__FP4Mobyf -- 1000 bytes. LEVEL3.REL 0x11CB50 (5 placements).
 *
 * Not a match. Profile rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x1AC; 7 of 250 words differ.
 * Frame and the pointer-select minimum match. Retail stores the stack copy
 * of the charge cap in the branch delay slot right after the int-to-float
 * conversion, whereas the compiled code defers that store to a later branch
 * delay slot. The two operands of the compare against 1.0 are also loaded
 * in the opposite order, which swaps the two float temporaries. This is
 * instruction scheduling.
 *
 * Per-frame update of the shard gun: winds down the fire delay timer, then
 * on button input either fires, charges (when the charge modification is
 * installed, consuming ammo and building up charge up to a level-dependent
 * cap) or plays the empty click and sets a cooldown.
 *
 * Reopen with the step comparison written as charge_step >= 1.0f (the
 * mirrored operand order) and the cap float computed in the expression that
 * feeds the minimum, so the load order and the stack store may follow
 * retail.
 */
typedef struct {
    char pad_00[0x14];
    unsigned int flags;           /* 0x14 */
} PadState;

typedef struct {
    char pad_00[0x80];
    PadState pad;                 /* 0x80 */
    char pad_98[0x1C8];
    unsigned long long buttons;   /* 0x260 */
} Player;

typedef struct {
    Player *player;               /* 0x00 */
    float charge;                 /* 0x04 */
    float charge_step;            /* 0x08 */
} ShardGunData;

typedef struct {
    char pad_00[0x5C];
    unsigned int level;           /* 0x5C */
    int ammo;                     /* 0x60 */
} GadgetData;

typedef struct {
    char pad_00[0x42];
    unsigned short flag;          /* 0x42 */
} GlobalVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char field_45;       /* 0x45 */
    char pad_46[0x12];
    ShardGunData *data;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                  /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern GlobalVars *pGV;
extern float D_L03_002D81B8[];
extern float D_L03_002D8170[];
extern SOUND_ASSET_HANDLE D_L03_003DAAA0;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle, float a, float b, int c, float d, unsigned char e, unsigned char f);
extern void ShardGun_ChargeEffect__FP4Moby(Moby *moby);
extern void ShardGun_StartFire__FP4Moby(Moby *moby);

static inline const float *min_ref(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void ShardGun_Update__FP4Mobyf(Moby *self)
{
    ShardGunData *data = self->data;
    Player *player = data->player;
    GadgetData *gadget = GADGET_GetData__FUi(3);
    GadgetData *ammo_data;
    PadState *pad;
    float max;
    float cap;

    if (MOBY_GetMobyAnim__FPC4Moby(self) == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->field_45 = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        }
    }
    self->timer -= 0.033333335f;
    if (self->timer < 0.0f) {
        self->timer = 0.0f;
    }
    if (self->timer > 0.0f) {
        return;
    }
    if (!(player->buttons & 0x2000000000ULL)) {
        return;
    }
    if (self->field_45 != 0) {
        return;
    }
    pad = &player->pad;
    ammo_data = GADGET_GetData__FUi(3);
    if (GADGET_IsModInstalled__FUiUi(3, 5)) {
        if ((pad->flags & 0x40) || (pGV->flag != 0 && (pad->flags & 0x200))) {
            if (ammo_data->ammo != 0) {
                data->charge += D_L03_002D81B8[gadget->level] * (1.0f / 60.0f);
                data->charge_step += D_L03_002D81B8[gadget->level] * (1.0f / 60.0f);
                max = (float)(gadget->level + 2);
                cap = max;
                if (1.0f <= data->charge_step) {
                    if (data->charge < max) {
                        data->charge_step = 0;
                        ammo_data->ammo--;
                    }
                }
                data->charge = *min_ref(&data->charge, &cap);
            } else if (data->charge <= 0.0f) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAAA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->timer = D_L03_002D8170[ammo_data->level] * 2.0f;
            }
            if (data->charge > 0.0f) {
                ShardGun_ChargeEffect__FP4Moby(self);
            }
            if (ammo_data->ammo != 0) {
                if (data->charge <= D_L03_002D81B8[gadget->level] * (1.0f / 60.0f)) {
                    ammo_data->ammo--;
                }
            }
        } else if (data->charge != 0.0f) {
            ShardGun_StartFire__FP4Moby(self);
        }
    } else if ((pad->flags & 0x40) || (pGV->flag != 0 && (pad->flags & 0x200))) {
        if (ammo_data->ammo != 0) {
            ammo_data->ammo--;
            ShardGun_StartFire__FP4Moby(self);
        } else {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAAA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->timer = D_L03_002D8170[ammo_data->level] * 2.0f;
        }
    }
}

/* TangleVineWeapon_Update__FP4Mobyf -- 840 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the weapon at the closest target or along the view, throws the held
 * blossom when the fire button is pressed and plays a click when there is
 * no ammunition left. The retail code adds the up axis times zero to the view
 * direction; the addition has no effect and is kept.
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

struct Moby;

typedef struct Sub {
    char pad_00[0xB4];
    void (*modifyJoints)(struct Moby *moby);    /* 0xB4 */
} Sub;

typedef struct PLAYER {
    char pad_00[0x264];
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct WeaponState {
    PLAYER *player;                 /* 0x00 */
    struct Moby *blossom;           /* 0x04 */
    char reticle[0x28];             /* 0x08 */
    VEC3 target;                    /* 0x30 */
    unsigned char targetValid;      /* 0x3C */
    unsigned char needsCallback;    /* 0x3D */
} WeaponState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2];
    Sub *sub;                       /* 0x48 */
    char pad_4C[0xC];
    WeaponState *state;             /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altFire;         /* 0x42 */
} GlobalVars;

typedef struct SoundHandle {
    int unk_00;
    int unk_04;
    int unk_08;
} SoundHandle;

extern GlobalVars *pGV;
extern unsigned int g_frameCount;
extern unsigned char D_L01_0026CAD0;
extern unsigned int D_L01_0026CAD4;
extern SoundHandle D_L01_003B0D80;
extern char G_tangleVineBlossomConfigFP[];
extern char G_tangleVineBlossomConfig[];
extern void TangleVineWeapon_PreDrawCallback__FP4Moby(Moby *moby);
extern void TangleVineWeapon_ModifyJointsCallback__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(
    Moby *moby, void (*callback)(Moby *), int stage);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h,
                                                                float vol, float pitch, int b,
                                                                float dist, unsigned char c, int d);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(const VEC3 *pos, float range,
                                                           unsigned int gadget, unsigned char *out);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(void *reticle, int locked, void *data,
                                                             int type);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const MATRIX4 *aim, VEC3 *target, void *reticle, const void *config,
    unsigned int flags);
extern int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const VEC3 *dir, VEC3 *target, void *reticle, const void *config,
    unsigned int flags);
extern void TangleVineBlossom_Fire__FP4MobyPC4VEC3(Moby *blossom, const VEC3 *target);
extern Moby *TangleVineBlossom_Spawn__Fv(void);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *in, float k)
{
    out->x += in->x * k;
    out->y += in->y * k;
    out->z += in->z * k;
}

static __inline__ void SpawnBlossom(WeaponState *state)
{
    state->blossom = TangleVineBlossom_Spawn__Fv();
    if (state->blossom != 0) {
        state->blossom->sub->modifyJoints = TangleVineWeapon_ModifyJointsCallback__FP4Moby;
    }
}

static __inline__ void Fire(Moby *self)
{
    WeaponState *state = self->state;

    self->mode = 17;
    if (state->blossom != 0) {
        TangleVineBlossom_Fire__FP4MobyPC4VEC3(state->blossom, &state->target);
    }
    SpawnBlossom(state);
    D_L01_0026CAD4 = g_frameCount + 150;
    GADGET_GetData__FUi(13)->ammo--;
}

void TangleVineWeapon_Update__FP4Mobyf(Moby *self, float dt)
{
    WeaponState *state = self->state;

    if (state->needsCallback) {
        MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(
            self, TangleVineWeapon_PreDrawCallback__FP4Moby, 1);
        state->needsCallback = 0;
    }
    if (self->mode == 0) {
        PLAYER *player = state->player;

        if (GADGET_GetData__FUi(13)->ammo == 0) {
            if ((player->abilities & 0x20) && g_frameCount + 150 > D_L01_0026CAD4
                && ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40)
                    || (pGV->altFire && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200)))) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0D80, 1.0f,
                                                                     1.0f, 1, 1.0f, 0, 0);
            }
        } else if (g_frameCount >= D_L01_0026CAD4) {
            int locked = 0;
            int firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);

            if (D_L01_0026CAD0) {
                Moby *target = GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(&self->pos, 10.0f,
                                                                             13, 0);

                if (target != 0) {
                    Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(state->reticle, 1, 0, 1);
                    locked = 1;
                    Copy(&state->target, &target->pos);
                    state->targetValid = 1;
                }
            }
            if (!locked) {
                const MATRIX4 *aim;

                Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(state->reticle, 0, 0, 1);
                aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
                if (firstPerson) {
                    state->targetValid =
                        Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
                            self, aim, &state->target, state->reticle, G_tangleVineBlossomConfigFP,
                            0);
                } else {
                    VEC3 dir;

                    Copy(&dir, (const VEC3 *)&aim->row[2]);
                    AddScaled(&dir, (const VEC3 *)&aim->row[1], 0.0f);
                    state->targetValid =
                        Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
                            self, &dir, &state->target, state->reticle, G_tangleVineBlossomConfig,
                            0);
                }
            }
            if ((player->abilities & 0x20) && state->targetValid
                && ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40)
                    || (pGV->altFire && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200)))) {
                Fire(self);
            }
        }
    }
}

/* KlunkKingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 360 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages Klunk in the Kingpin suit once the suit is active and not yet defeated: plays the hit
 * sound at most every twelve frames, reports the damage with the full and the present health to
 * the fight controller and takes the damage off the health. When no health is left the suit is
 * flagged as defeated, its defeat animation starts and its health is set to zero.
 * When the damage is more than the health, it is cut to the health there was, as in the damage
 * function of the leak in the dam; nothing reads it after that. The compiler removed this step. In
 * the retail code it only shows in the order of two instructions: the new health is stored in
 * front of its comparison with zero, and not behind it.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct KlunkKingpinContent {
    float health;                   /* 0x00 */
    char pad_04[0x54];
    int anim;                       /* 0x58 */
    char pad_5C[0x74];
    int hitSoundTimer;              /* 0xD0: frames before the next hit sound */
    unsigned char active;           /* 0xD4 */
} KlunkKingpinContent;

typedef struct KlunkKingpinParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} KlunkKingpinParams;

struct Moby {
    char pad_00[0x54];
    KlunkKingpinParams *params;     /* 0x54 */
    KlunkKingpinContent *content;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern int G_levelId;
extern const SOUND_ASSET_HANDLE G_kkSoundHandle[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(Moby *self, float damage, float maxHealth, float limit);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int a, float b, unsigned char number, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ void BlendAnim(Moby *self, int anim)
{
    self->content->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, 0.125f, 0, 1, 0.0f);
}

/* Takes the damage off the health; tells whether nothing is left. The damage is cut to the health there was. */
static __inline__ int LoseHealth(float *health, float *damage)
{
    *health -= *damage;
    if (*health < 0.0f)
        *damage += *health;
    return *health <= 0.0f;
}

int KlunkKingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    KlunkKingpinContent *content;
    KlunkKingpinParams *params;
    unsigned char defeated;

    if (type == 16)
        return 4;
    content = self->content;
    if (!content->active)
        return 1;
    if (self->flags & 8)
        return 1;
    if (content->hitSoundTimer <= 0) {
        content->hitSoundTimer = 12;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, G_kkSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    params = self->params;
    FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(params->controller, damage,
        ENEMYSTATS_GetHealth__FUiUib(0x88D45F7B, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), content->health);
    defeated = LoseHealth(&content->health, &damage);
    if (defeated) {
        self->flags |= 8;
        BlendAnim(self, 16);
        content->health = 0.0f;
        return 3;
    }
    return 2;
}

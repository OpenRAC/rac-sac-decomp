/* RoboRatchet_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 360 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages Klunk in the Ratchet suit once the suit is active and not yet defeated:
 * plays the hit sound at most every twelve frames, reports the damage with the full
 * and the present health to the fight controller, sets the value of the boss skill point
 * to 0x80 when it is between 1 and 63 (no longer possible), then takes the damage off the health. When no health
 * is left the suit is flagged as defeated, its defeat animation starts and its health
 * is set to zero. Returns 1 when the damage is ignored, 2 after a hit, 3 after the last
 * hit and 4 for the damage type that has no effect on it.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;
typedef struct FinalBossAnim FinalBossAnim;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct RoboRatchetContent {
    float health;                   /* 0x00 */
    char pad_04[0x54];
    char anim[0xA4];                /* 0x58: the blended animation */
    unsigned char active;           /* 0xFC */
    char pad_FD[7];
    int hitSoundTimer;              /* 0x104: frames before the next hit sound */
} RoboRatchetContent;

typedef struct RoboRatchetParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} RoboRatchetParams;

struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct SkillPointTempData {
    char pad_00[0x0D];
    unsigned char bossSkillPoint;   /* 0x0D */
} SkillPointTempData;

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern const SOUND_ASSET_HANDLE g_rrSoundHandle[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(Moby *self, float damage, float maxHealth, float limit);
extern void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(FinalBossAnim *self, Moby *moby, unsigned int anim);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *asset, float volume, float pitch, int a, float b, unsigned char number, int flag);

static __inline__ int AtMost(float value, float limit)
{
    int result;

    do {
        result = value <= limit;
    } while (0);
    return result;
}

/* Takes the damage off the health; tells whether nothing is left. */
static __inline__ int LoseHealth(float *health, float damage)
{
    *health -= damage;
    return AtMost(*health, 0.0f);
}

int RoboRatchet_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    RoboRatchetContent *content = self->content;
    RoboRatchetParams *params;
    unsigned char defeated;

    if (type == 16)
        return 4;
    if (!content->active)
        return 1;
    if (self->flags & 8)
        return 1;
    if (content->hitSoundTimer <= 0) {
        content->hitSoundTimer = 12;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, g_rrSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    params = self->params;
    FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(params->controller, damage,
        ENEMYSTATS_GetHealth__FUiUib(0x8FC03FBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), content->health);
    if (g_skillPointTempData.bossSkillPoint > 0 && g_skillPointTempData.bossSkillPoint < 64)
        g_skillPointTempData.bossSkillPoint = 0x80;
    defeated = LoseHealth(&content->health, damage);
    if (defeated) {
        self->flags |= 8;
        FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi((FinalBossAnim *)content->anim, self, 3);
        content->health = 0.0f;
        return 3;
    }
    return 2;
}

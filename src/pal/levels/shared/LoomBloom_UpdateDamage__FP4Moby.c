/* LoomBloom_UpdateDamage__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the life of a loom bloom and hurts what stands in it; the reach grows to its
 * full size during the first frames. The bloom is destroyed when its time is up.
 * As in the retail code, the power level of the gadget is asked for and not used.
 */

#define LOOM_BLOOM_GADGET 13
#define LOOM_BLOOM_DAMAGE 0xEB
#define GROW_TIME 16.0f
#define FULL_SIZE_TIME 184
#define FULL_RADIUS 1.5f

struct PLAYER;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LoomBloomState {
    struct Moby *vine;              /* 0x00 */
    float emitTime;                 /* 0x04 */
    int timeLeft;                   /* 0x08 */
} LoomBloomState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    LoomBloomState *state;          /* 0x58 */
} Moby;

extern struct PLAYER *g_pActivePlayer;
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(const VEC3 *center,
    float radius, int damage, Moby *source, struct PLAYER *player, unsigned int gadget, int field_5, int field_6,
    int field_7, const VEC3 *direction, unsigned char *hit);

void LoomBloom_UpdateDamage__FP4Moby(Moby *self)
{
    LoomBloomState *state = self->state;
    int growing;
    float radius;

    if (--state->timeLeft <= 0) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    growing = state->timeLeft - FULL_SIZE_TIME;
    if (growing > 0)
        radius = (1.0f - growing / GROW_TIME) * FULL_RADIUS;
    else
        radius = FULL_RADIUS;
    GADGET_GetCurrentPowerLevel__FUi(LOOM_BLOOM_GADGET);
    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(&self->pos, radius,
        LOOM_BLOOM_DAMAGE, self, g_pActivePlayer, LOOM_BLOOM_GADGET, 0x129, 0x101, 2, 0, 0);
}

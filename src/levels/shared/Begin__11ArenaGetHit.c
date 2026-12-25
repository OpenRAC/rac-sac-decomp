/* Begin__11ArenaGetHit -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hit animation and resets the timers of the hit reaction.
 */

struct Navigate;
struct Moby;
typedef struct Moby Moby;

typedef struct AnimData {
    unsigned int anim; /* 0x00 */
    float blend; /* 0x04 */
    float start; /* 0x08 */
} AnimData;

typedef struct LaunchAnims {
    unsigned char anims[4];
} LaunchAnims;

typedef struct KnockbackData {
    char pad_00[0x20];
} KnockbackData;

typedef struct GetHitData {
    KnockbackData knockback; /* 0x00 */
    struct Navigate *navigate; /* 0x20 */
    float field_24; /* 0x24 */
    LaunchAnims anims; /* 0x28 */
    unsigned char knockedBack; /* 0x2C */
    unsigned char finished; /* 0x2D */
    unsigned char animStep; /* 0x2E */
    float timer; /* 0x30 */
} GetHitData;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    struct GetHitData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} BehaviorOwner;

typedef struct KnockbackConfig {
    char pad_00[0x8];
} KnockbackConfig;

typedef struct ArenaGetHitConfig {
    const AnimData *anim; /* 0x00 */
    float hitInterval; /* 0x04 */
    KnockbackConfig knockback; /* 0x08 */
    float duration; /* 0x10 */
} ArenaGetHitConfig;

typedef struct ArenaGetHit {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
    char pad_08[0x8];
    const ArenaGetHitConfig *config; /* 0x10 */
    float hitTimer; /* 0x14 */
} ArenaGetHit;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(struct ArenaGetHit *self, const AnimData *anim, int restart, int loop, float time);

void Begin__11ArenaGetHit(ArenaGetHit *self)
{
    GetHitData *data = self->owner->data;

    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
    self->hitTimer = self->config->hitInterval;
    data->knockedBack = 0;
    data->finished = 0;
    data->timer = self->config->duration;
}

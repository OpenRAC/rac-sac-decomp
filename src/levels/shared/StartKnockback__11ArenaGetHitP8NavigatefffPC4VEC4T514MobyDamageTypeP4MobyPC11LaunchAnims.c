/* StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Knocks the enemy back and remembers the animations to play on the way.
 */

struct Navigate;
struct Moby;
struct VEC4;
typedef struct Moby Moby;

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

typedef struct ArenaGetHit {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
} ArenaGetHit;

extern const LaunchAnims G_kb_null_anims;

extern void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(KnockbackData *knockback, Moby *moby, float speed, float height, const struct VEC4 *direction, const struct VEC4 *point, Moby *attacker, unsigned char *step, LaunchAnims anims);

static __inline__ void StartKnockback(KnockbackData *knockback, Moby *moby, float speed, float height, const struct VEC4 *direction, const struct VEC4 *point, Moby *attacker, unsigned char *step, LaunchAnims anims)
{
    Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(knockback, moby, speed, height, direction, point, attacker, step, anims);
}

void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(ArenaGetHit *self, struct Navigate *navigate, float amount, float speed, float height, const struct VEC4 *direction, const struct VEC4 *point, int damageType, Moby *attacker, const LaunchAnims *anims)
{
    GetHitData *data = self->owner->data;

    StartKnockback(&data->knockback, self->owner->moby, speed, height, direction, point, attacker, 0, G_kb_null_anims);
    data->navigate = navigate;
    data->knockedBack = 1;
    data->field_24 = amount;
    data->timer = 0.0f;
    if (anims != 0) {
        data->anims = *anims;
        data->animStep = 0;
    } else {
        data->animStep = 0xFF;
    }
}

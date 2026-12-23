/* WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every moby in a sphere with the amount listed for the damage id.
 * Entries of kind 2 deal half of their listed amount.
 */

typedef struct VEC3 VEC3;
typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

typedef struct DamageInfo {
    int kind;                               /* 0x00 */
    float damage;                           /* 0x04 */
    char pad_08[8];
} DamageInfo;

extern DamageInfo g_weaponstats_damageInfo[];
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, float damage, PLAYER *player,
    unsigned int flags, int arg7, int arg8, int arg9, const VEC3 *direction, unsigned char *hit);

static __inline__ float GetDamage(int damageId)
{
    DamageInfo *info = &g_weaponstats_damageInfo[damageId];

    switch (info->kind) {
    case 2:
        return info->damage * 0.5f;
    case 0:
    case 1:
    default:
        return info->damage;
    }
}

int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player,
    unsigned int flags, int arg6, int arg7, int arg8, const VEC3 *direction, unsigned char *hit)
{
    return WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(
        center, radius, damageId, source, GetDamage(damageId), player,
        flags, arg6, arg7, arg8, direction, hit);
}

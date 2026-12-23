/* GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a reward to the running totals and drops the whole pickups they have
 * reached. A reward with a wave index is scaled by how often that wave was
 * already rewarded, and the count, two bits per wave, goes up by one.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct GCS_Reward {
    float bolts;                            /* 0x00 */
    float health;                           /* 0x04 */
    float score;                            /* 0x08 */
    float ammo;                             /* 0x0C */
} GCS_Reward;

typedef struct GlobalVars {
    char pad_00[0x199DC];
    unsigned char waveRewards[1];           /* 0x199DC, two bits per wave */
} GlobalVars;

typedef struct GcsState {
    char pad_00[0x4416C];
    GCS_Reward total;                       /* 0x4416C */
    char pad_4417C[0x2C];
    int table;                              /* 0x441A8 */
} GcsState;

extern GCS_Reward D_L24_0025A958[];
extern GCS_Reward D_L24_0025AA18[];
extern GlobalVars *pGV;
extern GcsState g_gcs;
extern void GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi(int id, const VEC3 *pos, float radius, int count);

static __inline__ int Min(int a, int b)
{
    return b > a ? a : b;
}

static __inline__ int GetRewardCount(int index)
{
    unsigned char *tables[2] = { pGV->waveRewards, pGV->waveRewards };
    unsigned char *bits = tables[g_gcs.table];

    return ((unsigned int)bits[(unsigned int)index >> 2] >> ((index & 3) * 2)) & 3;
}

static __inline__ void SetRewardCount(int index, int count)
{
    unsigned char *tables[2] = { pGV->waveRewards, pGV->waveRewards };
    unsigned char *bits = tables[g_gcs.table];
    unsigned int shift = (index & 3) * 2;

    bits[(unsigned int)index >> 2] = (bits[(unsigned int)index >> 2] & (~3 << shift)) | (count << shift);
}

static __inline__ void AddReward(GCS_Reward *total, const GCS_Reward *r)
{
    total->bolts += r->bolts;
    total->health += r->health;
    total->score += r->score;
    total->ammo += r->ammo;
}

static __inline__ void ScaleReward(GCS_Reward *r, const GCS_Reward *a, const GCS_Reward *b)
{
    r->bolts = a->bolts * b->bolts;
    r->health = a->health * b->health;
    r->score = a->score * b->score;
    r->ammo = a->ammo * b->ammo;
}

void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int wave, const VEC3 *pos, float radius)
{
    const GCS_Reward *weight = &D_L24_0025A958[id];
    int amount;

    if (wave >= 0) {
        int count = GetRewardCount(wave);
        GCS_Reward reward;

        ScaleReward(&reward, weight, &D_L24_0025AA18[count]);
        AddReward(&g_gcs.total, &reward);
        SetRewardCount(wave, Min(count + 1, 2));
    } else {
        AddReward(&g_gcs.total, weight);
    }
    amount = (int)g_gcs.total.bolts;
    if (amount > 0) {
        GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi(1, pos, radius, amount);
        g_gcs.total.bolts -= (float)amount;
    }
    amount = (int)g_gcs.total.health;
    if (amount > 0) {
        GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi(0, pos, radius, amount);
        g_gcs.total.health -= (float)amount;
    }
    amount = (int)g_gcs.total.ammo;
    if (amount > 0) {
        GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi(2, pos, radius, amount);
        g_gcs.total.ammo -= (float)amount;
    }
}

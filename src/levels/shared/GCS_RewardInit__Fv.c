/* GCS_RewardInit__Fv -- 1280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds up the rewards of every wave on the rail and of the asteroids, scales
 * the reward weights so that the totals reach the level's targets, and builds
 * the table with the first reward index of each curve point.
 *
 * The level's targets are first copied whole and all four fields are then assigned
 * again; the retail code does the same.
 */

#define GCS_REWARD_COUNT 12

typedef struct GCS_Reward {
    float bolts;                            /* 0x00 */
    float health;                           /* 0x04 */
    float score;                            /* 0x08 */
    float ammo;                             /* 0x0C */
} GCS_Reward;

typedef struct GCS_WaveConfig {
    char pad_00[0xC];
    int (*getReward)(GCS_Reward *out, const struct GCS_WaveConfig *config);     /* 0x0C */
} GCS_WaveConfig;

typedef struct GCS_Payload {
    struct GCS_Payload *next;               /* 0x00 */
    int kind;                               /* 0x04 */
    void *process;                          /* 0x08 */
    GCS_WaveConfig *config;                 /* 0x0C */
} GCS_Payload;

typedef struct GCS_CurvePoint {
    char pad_00[0x34];
    GCS_Payload *payload;                   /* 0x34 */
} GCS_CurvePoint;

typedef struct GCS_Curve {
    GCS_CurvePoint *points;                 /* 0x00 */
    int count;                              /* 0x04 */
} GCS_Curve;

typedef struct GCS_LevelConfig {
    char pad_00[0x14];
    GCS_Reward target;                      /* 0x14 */
} GCS_LevelConfig;

typedef struct GcsState {
    char pad_00[0x440AC];
    GCS_Reward weights[GCS_REWARD_COUNT];   /* 0x440AC */
    GCS_Reward total;                       /* 0x4416C */
    GCS_Reward scale;                       /* 0x4417C */
    char pad_4418C[0x10];
    unsigned short *pointRewards;           /* 0x4419C, first reward of each curve point */
    int waveRewardCount;                    /* 0x441A0 */
    int rewardCount;                        /* 0x441A4 */
    int table;                              /* 0x441A8 */
    GCS_LevelConfig *config;                /* 0x441AC */
} GcsState;

typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char unk_09;                   /* 0x09 */
    char pad_0A[3];
    unsigned char unk_0D;                   /* 0x0D */
} SkillPointTempData;

extern GCS_Curve D_L24_0035EE7C;
extern GcsState g_gcs;
extern GCS_Reward D_L24_0025A958[];
extern unsigned char D_L24_002C86AC;
extern SkillPointTempData g_skillPointTempData;

extern int GCSASTEROID_GetRewardSum__FP10GCS_Reward(GCS_Reward *out);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ void SetReward(GCS_Reward *r, float bolts, float health, float score, float ammo)
{
    r->bolts = bolts;
    r->health = health;
    r->score = score;
    r->ammo = ammo;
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

static __inline__ float Reciprocal(float x)
{
    return x <= 0.0f ? 0.0f : 1.0f / x;
}

/* Sets a byte unless a flag bit of the save is already set. */
static __inline__ void EnableUnlessFlag(int bit, unsigned char *p, int v)
{
    if (!GLOBAL_GetFlagBit__FUiUc(30, bit))
        *p = v;
}

void GCS_RewardInit__Fv(void)
{
    GCS_CurvePoint *points = D_L24_0035EE7C.points;
    int pointCount = D_L24_0035EE7C.count;
    GCS_Reward sum;
    GCS_Reward reward;
    GCS_Reward target;
    GCS_Reward inverse;
    int waveCount = 0;
    int asteroidCount;
    int total;
    unsigned int size;
    int first;
    float bolts;
    int i;

    SetReward(&sum, 0.0f, 0.0f, 0.0f, 0.0f);
    {
        GCS_CurvePoint *point;
        GCS_CurvePoint *end;

        for (point = points, end = &points[pointCount]; point != end; point++) {
            GCS_Payload *payload;

            for (payload = point->payload; payload != 0; payload = payload->next) {
                int kind = payload->kind;

                if (kind == 1)
                    break;
                if (kind == 0) {
                    waveCount += payload->config->getReward(&reward, payload->config);
                    AddReward(&sum, &reward);
                    break;
                }
            }
        }
    }
    asteroidCount = GCSASTEROID_GetRewardSum__FP10GCS_Reward(&reward);
    AddReward(&sum, &reward);

    bolts = g_gcs.config->target.bolts;
    if (GLOBALVARS_IsInReplayMode__Fv())
        bolts *= 10.0f;
    target = g_gcs.config->target;
    if (bolts == 0.0f)
        target.bolts = sum.bolts;
    else
        target.bolts = bolts;
    target.health = g_gcs.config->target.health == 0.0f ? sum.health : g_gcs.config->target.health;
    target.score = g_gcs.config->target.score == 0.0f ? sum.score : g_gcs.config->target.score;
    target.ammo = g_gcs.config->target.ammo == 0.0f ? sum.ammo : g_gcs.config->target.ammo;

    inverse.bolts = Reciprocal(sum.bolts);
    inverse.health = Reciprocal(sum.health);
    inverse.score = Reciprocal(sum.score);
    inverse.ammo = Reciprocal(sum.ammo);
    ScaleReward(&g_gcs.scale, &target, &inverse);

    total = waveCount + asteroidCount;
    size = pointCount * sizeof(unsigned short);
    for (i = 0; i < GCS_REWARD_COUNT; i++) {
        ScaleReward(&g_gcs.weights[i], &D_L24_0025A958[i], &g_gcs.scale);
        g_gcs.weights[i].bolts /= bolts;
    }
    g_gcs.rewardCount = total;

    first = 0;
    g_gcs.pointRewards = (unsigned short *)(size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0);
    {
        GCS_CurvePoint *point;
        GCS_CurvePoint *end;

        for (point = points, end = &points[pointCount]; point != end; point++) {
            GCS_Payload *payload;

            g_gcs.pointRewards[point - points] = first;
            for (payload = point->payload; payload != 0; payload = payload->next) {
                int kind = payload->kind;

                if (kind == 1)
                    break;
                if (kind == 0) {
                    GCS_Reward waveReward;

                    first += payload->config->getReward(&waveReward, payload->config);
                    break;
                }
            }
        }
    }
    g_gcs.waveRewardCount = first;

    EnableUnlessFlag(1, &D_L24_002C86AC, 1);
    if (!GLOBAL_GetFlagBit__FUiUc(30, 2)) {
        g_skillPointTempData.unk_0D = 1;
        g_skillPointTempData.unk_09 = 0;
    }
}

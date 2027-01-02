/* Arena2_PoisonRound__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Poisons the player again each time the poison has run out, and sets a vector in
 * each of the two objects that belong to the round.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyPoisonConfig {
    int duration;                   /* 0x00 */
    float damage;                   /* 0x04 */
    int unk_08;                     /* 0x08 */
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
} MobyPoisonConfig;

typedef struct RoundTarget {
    char pad_00[0x74];
    VEC3 field_74;                  /* 0x74 */
} RoundTarget;

typedef struct Arena2Params {
    char pad_00[0xAC];
    RoundTarget *field_AC;          /* 0xAC */
    RoundTarget *field_B0;          /* 0xB0 */
} Arena2Params;

typedef struct Moby {
    char pad_00[0x54];
    Arena2Params *params;           /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x278 - 0x264];
    float health;                   /* 0x278 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
typedef struct PoisonTimer {
    float time;
} PoisonTimer;

extern PoisonTimer D_L09_00292BEC;
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const MobyPoisonConfig *config);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void InitPoison(MobyPoisonConfig *config, int duration, float damage)
{
    config->unk_08 = 0;
    config->duration = duration;
    config->damage = damage;
    config->unk_10 = 0;
    config->unk_0C = 0;
}

int Arena2_PoisonRound__FP4Moby(Moby *self)
{
    MobyPoisonConfig config;
    PLAYER *player;
    Arena2Params *params;

    D_L09_00292BEC.time += 1.0f;
    player = g_pActivePlayer;
    InitPoison(&config, 125, player->health * 0.00025f);
    if (D_L09_00292BEC.time > config.duration) {
        MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(player->moby, &config);
        D_L09_00292BEC.time = 0.0f;
    }
    params = self->params;
    SetVec3(&params->field_AC->field_74, 0.0f, 0.0f, 0.0f);
    SetVec3(&params->field_B0->field_74, 0.0f, 1000.0f, 0.0f);
    return 0;
}

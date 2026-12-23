/* GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1 -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires one of the enemy guns: emits its muzzle flash and its bullet, bolt,
 * missile or bomb, then plays the sound of the gun.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FLASH_EmitterConfig {
    char pad_00[0x48];
} FLASH_EmitterConfig;

/* Muzzle flash of a gun and the particle system that draws it. */
typedef struct GunFlash {
    int system;                     /* 0x00 */
    FLASH_EmitterConfig config;     /* 0x04 */
} GunFlash;

typedef struct GCSPAR_EnemyBulletConfig {
    char pad_00[0x18];
} GCSPAR_EnemyBulletConfig;

typedef struct GCSPAR_EnemyBoltConfig {
    char pad_00[0x60];
} GCSPAR_EnemyBoltConfig;

typedef struct BulletGun {
    int system;                     /* 0x00 */
    GCSPAR_EnemyBulletConfig config; /* 0x04 */
    GunFlash flash;                 /* 0x1C */
} BulletGun;

typedef struct BoltGun {
    int system;                     /* 0x00 */
    GCSPAR_EnemyBoltConfig config;  /* 0x04 */
    GunFlash flash;                 /* 0x64 */
} BoltGun;

typedef struct MissileGun {
    int model;                      /* 0x00 */
    unsigned int firecracker;       /* 0x04 */
    char config[0x78];              /* 0x08 */
} MissileGun;

typedef struct BombGun {
    int model;                      /* 0x00 */
    unsigned int firecracker;       /* 0x04 */
    float firecrackerScale;         /* 0x08 */
    char config[0x148];             /* 0x0C */
} BombGun;

typedef struct GCSEnemyTroupe {
    char pad_00[0x4C];
} GCSEnemyTroupe;

typedef struct GcsState {
    char pad_00[0x20];
    int systems[1];                 /* 0x20 */
} GcsState;

/* A muzzle flash particle. */
typedef struct FlashParticle {
    float life;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const FLASH_EmitterConfig *config; /* 0x10 */
} FlashParticle;

struct GCSSOUND_Handle;

extern GcsState g_gcs;
extern const int D_L24_0025ADF8[];
extern const int D_L24_0025AE30[];
extern const int D_L24_0025AE68[];
extern BulletGun D_L24_00223D28[];
extern BoltGun D_L24_00223E60[];
extern MissileGun D_L24_0025ACF8[];
extern BombGun D_L24_00358E30[];
extern GCSEnemyTroupe g_gcsenemy_gun_missile_troupe[];
extern GCSEnemyTroupe g_gcsenemy_gun_bomb_troupe[];

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void GCSPAR_EmitEnemyBullet__FiPC4VEC3T1PC24GCSPAR_EnemyBulletConfig(int system, const VEC3 *pos, const VEC3 *dir, const GCSPAR_EnemyBulletConfig *config);
extern void GCSPAR_EmitEnemyBolt__FiPC4VEC3T1PC22GCSPAR_EnemyBoltConfig(int system, const VEC3 *pos, const VEC3 *dir, const GCSPAR_EnemyBoltConfig *config);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3T1f(unsigned int id, const VEC3 *pos, const VEC3 *dir, float scale);
extern void GCS_EnemyMissileEmit__FP27GCS_EnemyMissileActorTroupePC4VEC3T1(GCSEnemyTroupe *troupe, const VEC3 *pos, const VEC3 *dir);
extern void GCS_EnemyBombEmit__FP19GCS_EnemyBombTroupePC4VEC3T1(GCSEnemyTroupe *troupe, const VEC3 *pos, const VEC3 *dir);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, struct GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);

static __inline__ void EmitFlash(int system, const VEC3 *pos, const FLASH_EmitterConfig *config)
{
    int count;
    FlashParticle *particle = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        particle->life = 1.0f;
        particle->pos = *pos;
        particle->config = config;
    }
}

void GCSENEMY_Shoot__F14GCSENEMY_GunIDPC4VEC3T1(unsigned int gunId, const VEC3 *pos, const VEC3 *dir)
{
    switch (gunId) {
    case 0:
    case 1:
    case 8: {
        const BulletGun *gun = &D_L24_00223D28[D_L24_0025ADF8[gunId]];

        EmitFlash(g_gcs.systems[gun->flash.system], pos, &gun->flash.config);
        GCSPAR_EmitEnemyBullet__FiPC4VEC3T1PC24GCSPAR_EnemyBulletConfig(g_gcs.systems[gun->system], pos, dir, &gun->config);
        break;
    }
    case 2:
    case 3:
    case 11: {
        const BoltGun *gun = &D_L24_00223E60[D_L24_0025AE30[gunId]];

        EmitFlash(g_gcs.systems[gun->flash.system], pos, &gun->flash.config);
        GCSPAR_EmitEnemyBolt__FiPC4VEC3T1PC22GCSPAR_EnemyBoltConfig(g_gcs.systems[gun->system], pos, dir, &gun->config);
        break;
    }
    case 4:
    case 5:
    case 9:
    case 10: {
        int index = D_L24_0025AE68[gunId];

        GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(D_L24_0025ACF8[index].firecracker, pos);
        GCS_EnemyMissileEmit__FP27GCS_EnemyMissileActorTroupePC4VEC3T1(&g_gcsenemy_gun_missile_troupe[index], pos, dir);
        break;
    }
    case 7: {
        int index = gunId - 7;

        GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3T1f(D_L24_00358E30[index].firecracker, pos, dir, D_L24_00358E30[index].firecrackerScale);
        GCS_EnemyBombEmit__FP19GCS_EnemyBombTroupePC4VEC3T1(&g_gcsenemy_gun_bomb_troupe[index], pos, dir);
        break;
    }
    }
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(gunId + 23, pos, 0, 0, 0);
}

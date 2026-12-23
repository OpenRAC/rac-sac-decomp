/* GCSENEMY_RefreshConfig__Fv -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the tuning data of every enemy gun: bullets, bolts, missiles and
 * bombs, with their muzzle flashes.
 */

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

typedef struct GCS_EnemyMissileConfig {
    char pad_00[0x78];
} GCS_EnemyMissileConfig;

typedef struct GCS_EnemyBombConfig {
    char pad_00[0x148];
} GCS_EnemyBombConfig;

typedef struct MissileGun {
    int model;                      /* 0x00 */
    unsigned int firecracker;       /* 0x04 */
    GCS_EnemyMissileConfig config;  /* 0x08 */
} MissileGun;

typedef struct BombGun {
    int model;                      /* 0x00 */
    unsigned int firecracker;       /* 0x04 */
    float firecrackerScale;         /* 0x08 */
    GCS_EnemyBombConfig config;     /* 0x0C */
} BombGun;

typedef struct GCSEnemyTroupe {
    char pad_00[0x4C];
} GCSEnemyTroupe;

extern BulletGun D_L24_00223D28[];
extern BoltGun D_L24_00223E60[];
extern MissileGun D_L24_0025ACF8[];
extern BombGun D_L24_00358E30[];
extern GCSEnemyTroupe g_gcsenemy_gun_missile_troupe[];
extern GCSEnemyTroupe g_gcsenemy_gun_bomb_troupe[];

extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);
extern void GCSPAR_RefreshEnemyBoltConfig__FP22GCSPAR_EnemyBoltConfig(GCSPAR_EnemyBoltConfig *config);
extern void GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig(GCSEnemyTroupe *troupe, const GCS_EnemyMissileConfig *config);
extern void GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig(GCS_EnemyBombConfig *config);
extern void GCS_RefreshEnemyBombTroupe__FP19GCS_EnemyBombTroupePC19GCS_EnemyBombConfig(GCSEnemyTroupe *troupe, const GCS_EnemyBombConfig *config);

void GCSENEMY_RefreshConfig__Fv(void)
{
    {
        unsigned int i;

        for (i = 0; i < 3; i++)
            FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L24_00223D28[i].flash.config);
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            GCSPAR_RefreshEnemyBoltConfig__FP22GCSPAR_EnemyBoltConfig(&D_L24_00223E60[i].config);
            FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L24_00223E60[i].flash.config);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++)
            GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig(&g_gcsenemy_gun_missile_troupe[i], &D_L24_0025ACF8[i].config);
    }
    {
        unsigned int i;

        for (i = 0; i < 1; i++) {
            GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig(&D_L24_00358E30[i].config);
            GCS_RefreshEnemyBombTroupe__FP19GCS_EnemyBombTroupePC19GCS_EnemyBombConfig(&g_gcsenemy_gun_bomb_troupe[i], &D_L24_00358E30[i].config);
        }
    }
}

/* NightWatchmanMobile_TypePostReset__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the speed of the night watchman's laser bolts, scaled by the enemy
 * projectile speed coefficient, and refreshes their configuration.
 */

struct MobyType;

typedef struct LASERBOLT_Config {
    float speed;                            /* 0x00 */
    char pad_04[0xAC];
} LASERBOLT_Config;

extern LASERBOLT_Config D_L01_003B08F8;
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(LASERBOLT_Config *config);

void NightWatchmanMobile_TypePostReset__FP8MobyType(struct MobyType *type)
{
    D_L01_003B08F8.speed = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (10.0f * (1.0f / 25.0f));
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(&D_L01_003B08F8);
}

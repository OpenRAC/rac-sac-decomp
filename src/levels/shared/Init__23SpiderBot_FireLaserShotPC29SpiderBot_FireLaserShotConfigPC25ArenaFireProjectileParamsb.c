/* Init__23SpiderBot_FireLaserShotPC29SpiderBot_FireLaserShotConfigPC25ArenaFireProjectileParamsb -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the laser's configuration and initializes the common attack with the
 * part they share.
 */

typedef struct ArenaFireProjectileConfig ArenaFireProjectileConfig;
typedef struct ArenaFireProjectileParams ArenaFireProjectileParams;

typedef struct SpiderBot_FireLaserShotConfig {
    const ArenaFireProjectileConfig *common;    /* 0x00 */
} SpiderBot_FireLaserShotConfig;

typedef struct SpiderBot_FireLaserShot {
    char pad_00[0x20];
    const SpiderBot_FireLaserShotConfig *config;    /* 0x20 */
} SpiderBot_FireLaserShot;

extern void Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(SpiderBot_FireLaserShot *self,
    const ArenaFireProjectileConfig *config, const ArenaFireProjectileParams *params, int flag);

void Init__23SpiderBot_FireLaserShotPC29SpiderBot_FireLaserShotConfigPC25ArenaFireProjectileParamsb(SpiderBot_FireLaserShot *self,
    const SpiderBot_FireLaserShotConfig *config, const ArenaFireProjectileParams *params, int flag)
{
    self->config = config;
    Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(self, config->common, params, flag);
}

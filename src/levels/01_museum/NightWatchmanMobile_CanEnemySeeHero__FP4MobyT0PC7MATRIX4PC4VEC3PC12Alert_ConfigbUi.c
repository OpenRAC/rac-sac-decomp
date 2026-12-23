/* NightWatchmanMobile_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a patrolling night watchman sees the hero: with his flashlight
 * while all is calm, by the default test once there is an alert or his light is gone.
 */

struct VEC3;
struct MATRIX4;
struct Alert_Config;
struct Flashlight;

typedef struct NightWatchmanMobileContent {
    char pad_00[0x48];
    int alertLevel;             /* 0x48 */
    char pad_4C[0x1C];
    struct Flashlight *flashlight;  /* 0x68 */
} NightWatchmanMobileContent;

/* A moby begins with its matrix. */
typedef struct Moby {
    char pad_00[0x58];
    NightWatchmanMobileContent *state;  /* 0x58 */
} Moby;

extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *alert, struct VEC3 *pos);
extern int Alert_HasSomeoneBeenDamaged__FP4Moby(Moby *alert);
extern int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *hero, const struct MATRIX4 *enemy, const struct VEC3 *pos,
    const struct Alert_Config *config, int flag, unsigned int mask);
extern int NightWatchmanMobile_CanSeePlayer__FP4Moby(Moby *self);

int NightWatchmanMobile_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *hero, const struct MATRIX4 *enemy, const struct VEC3 *pos,
    const struct Alert_Config *config, int flag, unsigned int mask)
{
    Moby *self = (Moby *)enemy;
    NightWatchmanMobileContent *content = self->state;

    if (content->alertLevel == 3 || content->flashlight == 0 || Alert_CheckAlerted__FP4MobyP4VEC3(alert, 0)
        || Alert_HasSomeoneBeenDamaged__FP4Moby(alert)) {
        return Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
            alert, hero, enemy, pos, config, flag, mask);
    }
    return NightWatchmanMobile_CanSeePlayer__FP4Moby(self);
}

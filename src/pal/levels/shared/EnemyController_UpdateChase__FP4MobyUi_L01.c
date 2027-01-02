/* EnemyController_UpdateChase__FP4MobyUi -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leads one enemy to its place around the chased target. Tells whether it is
 * on its way, has arrived or took too long.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    struct ControllerParams *params; /* 0x54 */
    struct ControlledEnemy *enemies; /* 0x58 */
} Moby;

typedef struct ControllerParams {
    char pad_00[0x2C];
    float waitTime;                 /* 0x2C */
} ControllerParams;

/* One enemy led by the controller. */
typedef struct ControlledEnemy {
    Moby *moby;                     /* 0x00 */
    VEC2 *target;                   /* 0x04, start of the navigation data */
    char pad_08[0x12];
    unsigned short flags;           /* 0x1A */
    float timer;                    /* 0x1C */
} ControlledEnemy;

enum { ENEMY_IDLE, ENEMY_GIVE_UP, ENEMY_ARRIVED, ENEMY_MOVING };

extern void EnemyController_GetChasePos__FP4MobyUiP4VEC2(Moby *self, unsigned int index, VEC2 *out);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(void *navigate, const VEC3 *pos, int now);

#define ABS(x) __builtin_fabsf(x)

int EnemyController_UpdateChase__FP4MobyUi(Moby *self, unsigned int index)
{
    ControlledEnemy *enemy = &self->enemies[index];
    ControllerParams *params = self->params;

    if (enemy->flags & 1) {
        Moby *moby = enemy->moby;
        VEC2 *target = enemy->target;
        VEC2 chase;
        VEC3 pos;

        EnemyController_GetChasePos__FP4MobyUiP4VEC2(self, index, &chase);
        pos.x = chase.x;
        pos.z = chase.y;
        pos.y = moby->pos.y;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(enemy->target, &pos, 0);
        if (ABS(moby->pos.x - target->x) > 0.3f || ABS(moby->pos.z - target->y) > 0.3f) {
            enemy->timer -= 1.0f / 25.0f;
            if (enemy->timer <= 0.0f) {
                return ENEMY_GIVE_UP;
            }
            return ENEMY_MOVING;
        }
        if (enemy->flags & 2) {
            return ENEMY_ARRIVED;
        }
        enemy->timer = params->waitTime;
        return ENEMY_MOVING;
    }
    return ENEMY_IDLE;
}

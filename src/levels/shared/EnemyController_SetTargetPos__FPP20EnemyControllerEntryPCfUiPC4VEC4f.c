/* EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends every enemy of the list to its place on a circle around a centre,
 * given by one angle per enemy.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct EnemyControllerEntry {
    Moby *moby;                 /* 0x00 */
    Navigate *navigate;         /* 0x04 */
} EnemyControllerEntry;

extern float cosf(float x);
extern float sinf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

void EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(EnemyControllerEntry **entries, const float *angles, unsigned int count, const VEC4 *center, float radius)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        VEC4 pos;

        pos.x = center->x + radius * cosf(angles[i]);
        pos.y = entries[i]->moby->pos.y;
        pos.z = center->z + radius * sinf(angles[i]);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(entries[i]->navigate, (const VEC3 *)&pos, 0);
    }
}

/* ButtonWallMounted_AreEnemiesInPushTrigger__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an enemy stands inside the trigger the button is pushed from.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    void *trigger; /* 0x00 */
} ButtonParams;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;             /* 0x30 */
    char pad_3C[0x18];
    ButtonParams *params; /* 0x54 */
} Moby;

extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const void *trigger, VEC3 *min, VEC3 *max);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern int MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii(Moby **found, int max, const VEC3 *lower,
    const VEC3 *upper, int a, int b, int c);

int ButtonWallMounted_AreEnemiesInPushTrigger__FP4Moby(Moby *self)
{
    ButtonParams *params = self->params;
    Moby *found[5];
    VEC3 lower;
    VEC3 upper;
    int count;
    int i;

    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(params->trigger, &lower, &upper);
    count = MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii(found, 5, &lower, &upper, 0x29, 1, 2);
    for (i = 0; i < count; i++) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &found[i]->pos)) {
            return 1;
        }
    }
    return 0;
}

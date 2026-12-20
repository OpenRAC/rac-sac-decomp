/* Update__11AlertGetHitf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the desired default state for the alert behaviour data, stores
 * it on the object, and then runs the base get-hit update with the same
 * strength value.
 */

extern void *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(void *state, void *data);
extern void Update__11BasicGetHitf(char *self, float strength);

void Update__11AlertGetHitf(char *self, float strength)
{
    char *data = *(char **)(self + 0x18);

    *(void **)(self + 0x10) = STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(*(void **)(data + 0xC), data);
    Update__11BasicGetHitf(self, strength);
}

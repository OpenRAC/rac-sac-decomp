/* Update__13AlertPlayAnimf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the desired default state for the alert behaviour data, stores
 * it on the object, and then runs the base play-animation update with the
 * same value.
 */

extern void *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(void *state, void *data);
extern void Update__13BasicPlayAnimf(char *self, float value);

void Update__13AlertPlayAnimf(char *self, float value)
{
    char *data = *(char **)(self + 0x14);

    *(void **)(self + 0x10) = STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(*(void **)(data + 0xC), data);
    Update__13BasicPlayAnimf(self, value);
}

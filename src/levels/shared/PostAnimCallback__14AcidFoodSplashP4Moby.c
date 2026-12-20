/* PostAnimCallback__14AcidFoodSplashP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the smoke effect for the splash, then applies damage when the
 * float at offset 0x18 is positive.
 */

extern void DoSmoke__14AcidFoodSplash(char *self);
extern void DoDamage__14AcidFoodSplash(char *self);

void PostAnimCallback__14AcidFoodSplashP4Moby(char *self)
{
    DoSmoke__14AcidFoodSplash(self);
    if (*(float *)(self + 0x18) > 0.0f)
        DoDamage__14AcidFoodSplash(self);
}

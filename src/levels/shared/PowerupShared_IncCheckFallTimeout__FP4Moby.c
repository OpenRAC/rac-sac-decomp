/* PowerupShared_IncCheckFallTimeout__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the object's fall timer by the global step and destroys the
 * object once the timer passes five. Returns non-zero when it destroyed it.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1DB678.c.
 */

extern char *Inst__3Ape(void);
extern void MOBY_DestroyMoby__FP4MobybN21(void *self, int a, int b, int c);

typedef struct PowerupFallMoby {
    char pad00[0x70];
    float fallTimer;            /* 0x70 */
} PowerupFallMoby;

int PowerupShared_IncCheckFallTimeout__FP4Moby(PowerupFallMoby *self)
{
    float step = *(float *)(Inst__3Ape() + 4);
    float f = self->fallTimer + step;

    self->fallTimer = f;
    if (5.0f < f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 1;
    }
    return 0;
}

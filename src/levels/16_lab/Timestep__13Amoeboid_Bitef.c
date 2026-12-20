/* Timestep__13Amoeboid_Bitef -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the timer down by the elapsed time, clamps it at zero, then runs
 * the base conditional-melee timestep.
 */

struct Amoeboid_Bite {
    char pad_00[0x18];
    float timer;                    /* 0x18 */
};

extern void Timestep__16ConditionalMeleef(void *self, float elapsed);

void Timestep__13Amoeboid_Bitef(struct Amoeboid_Bite *self, float elapsed)
{
    float t = self->timer - elapsed;

    self->timer = t;
    if (t <= 0.0f)
        self->timer = 0.0f;
    Timestep__16ConditionalMeleef(self, elapsed);
}

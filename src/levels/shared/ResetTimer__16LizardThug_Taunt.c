/* ResetTimer__16LizardThug_Taunt -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the delay before the next taunt at random, between 15 and 35 seconds.
 */

typedef struct Taunt {
    char pad_00[0x14];
    float timer;                    /* 0x14 */
} Taunt;

extern int rand(void);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

void ResetTimer__16LizardThug_Taunt(Taunt *self)
{
    self->timer = RandomRange(15.0f, 35.0f);
}

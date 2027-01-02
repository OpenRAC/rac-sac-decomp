/* SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe -- 120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a spike lowering: resets the spike's timer to one and gives it a
 * random height value in the range set by the fixed scale and offset.
 */

struct SpikeActor {
    char pad_00[0x30];
    float height_30;            /* 0x30 */
    float timer_34;             /* 0x34 */
};

struct SpikeActorTroupe;

extern int rand(void);

/* Random value between base and base + range. */
static __inline__ float RandomFloat(float base, float range)
{
    float r = (float)rand() * (1.0f / 2147483648.0f);

    return r * range + base;
}

int SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe(struct SpikeActor *self, struct SpikeActorTroupe *troupe)
{
    self->height_30 = RandomFloat(1.0f / (0.5f * 25.0f), -(1.0f / 25.0f));
    self->timer_34 = 1.0f;
    return 0;
}

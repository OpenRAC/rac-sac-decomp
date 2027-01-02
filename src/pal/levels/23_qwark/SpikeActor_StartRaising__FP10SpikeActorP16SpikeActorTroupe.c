/* SpikeActor_StartRaising__FP10SpikeActorP16SpikeActorTroupe -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a spike raising: clears the spike's counter and gives it a random
 * height value in the range set by the fixed scale and offset.
 */

struct SpikeActor {
    char pad_00[0x30];
    float height_30;            /* 0x30 */
    int counter_34;             /* 0x34 */
};

struct SpikeActorTroupe;

extern int rand(void);

int SpikeActor_StartRaising__FP10SpikeActorP16SpikeActorTroupe(struct SpikeActor *self, struct SpikeActorTroupe *troupe)
{
    float scale;
    float r;

    scale = 1.0f / (1.5f * 25.0f) - 1.0f / (0.3f * 25.0f);
    r = (float)rand();
    self->counter_34 = 0;
    self->height_30 = r * (1.0f / 2147483648.0f) * scale + 1.0f / (0.3f * 25.0f);
    return 0;
}

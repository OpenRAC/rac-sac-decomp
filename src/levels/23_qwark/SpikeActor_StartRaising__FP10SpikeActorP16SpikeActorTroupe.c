/* SpikeActor_StartRaising__FP10SpikeActorP16SpikeActorTroupe -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

    scale = -(4.0f / 45.0f);
    r = (float)rand();
    self->counter_34 = 0;
    self->height_30 = r * (1.0f / 2147483648.0f) * scale + (1.0f / 9.0f);
    return 0;
}

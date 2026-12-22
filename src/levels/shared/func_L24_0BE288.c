/* func_L24_0BE288 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the animation accumulator embedded in an actor.
 */

typedef struct LWANIM_Accumulator {
    int state;
} LWANIM_Accumulator;

typedef struct AnimatedActor {
    char pad_00[0x30];
    LWANIM_Accumulator accumulator;     /* 0x30 */
} AnimatedActor;

extern int LWANIM_AccumulatorAnimate__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);

int func_L24_0BE288(AnimatedActor *actor)
{
    return LWANIM_AccumulatorAnimate__FP18LWANIM_Accumulator(&actor->accumulator);
}

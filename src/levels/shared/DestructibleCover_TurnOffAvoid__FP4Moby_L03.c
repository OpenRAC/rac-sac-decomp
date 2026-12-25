/* DestructibleCover_TurnOffAvoid__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the cover's avoid trigger out of the collection it was put into.
 */

typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct CoverParams {
    Trigger *trigger;               /* 0x00 */
    Moby *collection;               /* 0x04 */
} CoverParams;

struct Moby {
    char pad_00[0x54];
    CoverParams *params;            /* 0x54 */
};

extern void TriggerCollection_Remove__FP4MobyP7Trigger(Moby *collection, Trigger *trigger);

void DestructibleCover_TurnOffAvoid__FP4Moby(Moby *self)
{
    CoverParams *params = self->params;

    if (params->collection != 0 && params->trigger != 0) {
        TriggerCollection_Remove__FP4MobyP7Trigger(params->collection, params->trigger);
    }
}

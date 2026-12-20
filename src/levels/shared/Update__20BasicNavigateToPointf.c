/* Update__20BasicNavigateToPointf -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one step of the go-to-point navigation, stores its result in the
 * owner's result slot and reports the owner moby as moved.
 */

struct Navigate;
struct Moby;

struct BasicNavToPointOwner {
    unsigned char pad_00[0x0C];
    int *result;                                          /* 0x0C */
    struct Moby *moby;                                    /* 0x10 */
};

struct BasicNavToPointArgs {
    unsigned char pad_00[0x04];
    void *params;                                         /* 0x04 */
    float amount;                                         /* 0x08 */
};

struct BasicNavToPoint {
    unsigned char pad_00[0x04];
    struct BasicNavToPointOwner *owner;                   /* 0x04 */
    unsigned char pad_08[0x04];
    struct BasicNavToPointArgs *args;                     /* 0x0C */
    struct Navigate *nav;                                 /* 0x10 */
    unsigned char pad_14[0x08];
    unsigned int flags;                                   /* 0x1C */
};

extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(struct Navigate *nav, struct Moby *moby,
                                                                      void *params, unsigned int flags, float amount);
extern void MOBY_Moved__FP4Moby(struct Moby *moby);

void Update__20BasicNavigateToPointf(struct BasicNavToPoint *self, float dt)
{
    struct BasicNavToPointOwner *owner = self->owner;
    struct BasicNavToPointArgs *args = self->args;
    int *out = owner->result;
    int result;

    result = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->nav, owner->moby, args->params,
                                                                        self->flags, args->amount);
    *out = result;
    MOBY_Moved__FP4Moby(self->owner->moby);
}

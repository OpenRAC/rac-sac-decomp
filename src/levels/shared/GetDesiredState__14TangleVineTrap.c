/* GetDesiredState__14TangleVineTrap -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the trap's next state when it should leave the current one,
 * otherwise the trap itself (stay in the current state).
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03BD08.c.
 */
typedef struct TangleVineTrap {
    char pad_00[0x10];
    struct TangleVineTrap *next_10; /* 0x10 */
} TangleVineTrap;

extern int ShouldLeaveState__C14TangleVineTrap(const TangleVineTrap *self);

TangleVineTrap *GetDesiredState__14TangleVineTrap(TangleVineTrap *self)
{
    if (ShouldLeaveState__C14TangleVineTrap(self) != 0)
        return self->next_10;
    return self;
}

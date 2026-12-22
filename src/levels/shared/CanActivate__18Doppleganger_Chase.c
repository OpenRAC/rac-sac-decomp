/* CanActivate__18Doppleganger_Chase -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can start its chase: only once it is awake, in its
 * third phase, and when the ordinary chase can start.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char awake;            /* 0x3D */
    char pad_3E[0x16];
    int phase;                      /* 0x54 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct Unit {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} Unit;

typedef struct Doppleganger_Chase {
    char pad_00[4];
    Unit *unit;                     /* 0x04 */
} Doppleganger_Chase;

extern int CanActivate__16ConditionalChase(Doppleganger_Chase *self);

static __inline__ int CanActivateBase(Doppleganger_Chase *self)
{
    return CanActivate__16ConditionalChase(self) != 0;
}

unsigned char CanActivate__18Doppleganger_Chase(Doppleganger_Chase *self)
{
    const DopplegangerState *state = self->unit->moby->state;
    long long canActivate = 0;

    if (state->awake && state->phase == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}

/* GetDesiredState__17CasinoTouristTurn -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CanActivate__14MovingOnGround.c.
 *
 * Returns the turn's own state pointer while the actor's speed is above a
 * small threshold, otherwise returns the fallback state stored at +0x10.
 */

struct TouristActor {
    unsigned char pad_00[0x70];  /* 0x00 */
    float speed;                 /* 0x70 */
};

struct TouristMachine {
    unsigned char pad_00[0x10];  /* 0x00 */
    struct TouristActor *actor;  /* 0x10 */
};

struct CasinoTouristTurn {
    unsigned char pad_00[0x4];          /* 0x00 */
    struct TouristMachine *machine;     /* 0x04 */
    unsigned char pad_08[0x8];          /* 0x08 */
    void *fallbackState;                /* 0x10 */
};

void *GetDesiredState__17CasinoTouristTurn(struct CasinoTouristTurn *self)
{
    if (0.01f < self->machine->actor->speed)
        return self;
    return self->fallbackState;
}

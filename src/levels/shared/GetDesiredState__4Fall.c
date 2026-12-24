/* GetDesiredState__4Fall -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows a fall: the one the fall state calls for, else the
 * first of the other states that can start, else the fall itself.
 */

typedef struct State {
    int field_00;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    char pad_08[4];
} State;

typedef struct CLANK {
    char pad_000[0xAD8];
    char stateDoubleJump[0x10];             /* 0xAD8 */
    char statePostJump[0xC];                /* 0xAE8 */
    char stateGlide[0xC0];                  /* 0xAF4 */
    char stateLedgeGrab[0x11C];             /* 0xBB4 */
    char stateAerialAttack[0x30];           /* 0xCD0 */
    char stateDrown[0x10];                  /* 0xD00 */
    char stateBounce[0x18];                 /* 0xD10 */
    char stateNoWalkFall[0x4C9];            /* 0xD28 */
    unsigned char fallState;                /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *owner;                           /* 0x10 */
} StateMachine;

extern int CanActivate__10DoubleJump(void *state);
extern int CanActivate__9LedgeGrab(void *state);
extern int CanActivate__17ClankAerialAttack(void *state);
extern int CanActivate__5Glide(void *state);
extern int CanActivate__10ClankDrown(void *state);

void *GetDesiredState__4Fall(State *self)
{
    CLANK *clank = self->machine->owner;
    void *doubleJump, *ledgeGrab, *aerialAttack, *glide;

    if (clank->fallState == 1) {
        return clank->statePostJump;
    }
    if (clank->fallState == 3) {
        return clank->stateDrown;
    }
    if (clank->fallState == 2) {
        return clank->stateNoWalkFall;
    }
    if (clank->fallState == 4) {
        return clank->stateBounce;
    }
    doubleJump = clank->stateDoubleJump;
    if (CanActivate__10DoubleJump(doubleJump)) {
        return doubleJump;
    }
    ledgeGrab = clank->stateLedgeGrab;
    if (CanActivate__9LedgeGrab(ledgeGrab)) {
        return ledgeGrab;
    }
    aerialAttack = clank->stateAerialAttack;
    if (CanActivate__17ClankAerialAttack(aerialAttack)) {
        return aerialAttack;
    }
    glide = clank->stateGlide;
    if (CanActivate__5Glide(glide)) {
        return glide;
    }
    if (CanActivate__10ClankDrown(clank->stateDrown)) {
        return clank->stateDrown;
    }
    return self;
}

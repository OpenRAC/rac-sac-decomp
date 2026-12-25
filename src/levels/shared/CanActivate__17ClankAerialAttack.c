/* CanActivate__17ClankAerialAttack -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Clank can start the attack: he has the gadget, is in the air, the button
 * is pressed and ground was found at most 3 units below him.
 */

typedef struct CLANK {
    char pad_000[0x98];
    int pressed;                /* 0x098 */
    char pad_09C[0x18D];
    unsigned char groundFound;  /* 0x229 */
    char pad_22A[0xE];
    float groundDistance;       /* 0x238 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *clank;               /* 0x10 */
} StateMachine;

typedef struct ClankAerialAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} ClankAerialAttack;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int CLANK_IsOnGround__FP6PLAYER(CLANK *clank);

int CanActivate__17ClankAerialAttack(ClankAerialAttack *self)
{
    CLANK *clank = self->machine->clank;
    int result = 0;

    if (GADGET_PlayerHasGadget__FUi(0x20) && !CLANK_IsOnGround__FP6PLAYER(clank)
        && (clank->pressed & 0x20) && clank->groundFound && clank->groundDistance <= 3.0f) {
        result = 1;
    }
    return result;
}

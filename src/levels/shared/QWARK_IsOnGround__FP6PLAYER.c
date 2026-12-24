/* QWARK_IsOnGround__FP6PLAYER -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether Qwark is on the ground: he is neither jumping nor falling.
 */

typedef struct State {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0xABC];
    State *currentState;                    /* 0xABC */
    char pad_AC0[0x24];
    State fall;                             /* 0xAE4 */
    char pad_AF0[0xC];
    State jump;                             /* 0xAFC */
} PLAYER;

/* C++ bool result. */
typedef struct Bool { unsigned char value; } Bool;

Bool QWARK_IsOnGround__FP6PLAYER(PLAYER *self)
{
    Bool onGround;

    onGround.value = self->currentState != &self->jump && self->currentState != &self->fall;
    return onGround;
}

/* CanActivate__10DoubleJump -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player can jump again in the air: he has the backpack, is
 * still within the time allowed while falling, and presses a jump button.
 */

typedef struct PLAYER {
    char pad_00[0x98];
    unsigned int pressed;                   /* 0x98 */
    char pad_9C[0x14];
    float verticalSpeed;                    /* 0xB0 */
    char pad_B4[0x113F];
    unsigned char field_11F3;               /* 0x11F3 */
} PLAYER;

typedef struct ClankRocketData {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    int field_08;                           /* 0x08 */
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
} ClankRocketData;

typedef struct DoubleJumpData {
    ClankRocketData rockets;                /* 0x00 */
    int framesLeft;                         /* 0x18 */
} DoubleJumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    DoubleJumpData *data;                   /* 0x0C */
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct DoubleJump {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    float timer;                            /* 0x0C */
} DoubleJump;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;                /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);

int CanActivate__10DoubleJump(DoubleJump *self)
{
    PLAYER *player = self->machine->player;

    if (GADGET_PlayerHasGadget__FUi(0x20)
        && self->timer != 0.0f
        && !player->field_11F3
        && (player->verticalSpeed >= 0.0f || self->timer-- > 0.0f)
        && ((player->pressed & 0x80) || (pGV->field_42 && (player->pressed & 0x100))))
        return 1;
    return 0;
}

/* CanActivate__9ClankJump -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Clank jumps: the jump button was pressed, or with the alternate
 * controls the other jump button outside the first person view.
 */

typedef struct PLAYER {
    char pad_00[0x98];
    unsigned int pressed;           /* 0x98 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);

int CanActivate__9ClankJump(State *self)
{
    PLAYER *player = self->machine->player;
    unsigned int pressed = player->pressed;

    if ((pressed & 0x80) ||
        (pGV->altControls && (pressed & 0x100) && !FIRSTPERSON_IsActive__FP6PLAYER(player)))
        return 1;
    return 0;
}

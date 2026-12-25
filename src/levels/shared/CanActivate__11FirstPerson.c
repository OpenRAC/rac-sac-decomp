/* CanActivate__11FirstPerson -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the player may enter first person with the present input.
 */

typedef struct PLAYER {
    char pad_00[0x98];
    unsigned int input;             /* 0x98 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct FirstPerson {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} FirstPerson;

extern int FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(PLAYER *player, unsigned int *input);

int CanActivate__11FirstPerson(FirstPerson *self)
{
    PLAYER *player = self->machine->player;

    return FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(player, &player->input);
}

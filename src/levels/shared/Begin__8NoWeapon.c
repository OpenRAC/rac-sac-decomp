/* Begin__8NoWeapon -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the weapon in the player's hand away and returns the right arm to its empty
 * handed pose.
 */

typedef struct PLAYER PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct NoWeapon {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} NoWeapon;

extern void WEAPON_Disarm__FP6PLAYER(PLAYER *player);
extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(PLAYER *player, unsigned int a, unsigned int b, unsigned int c, float d, float e);

void Begin__8NoWeapon(NoWeapon *self)
{
    PLAYER *player = self->machine->player;

    WEAPON_Disarm__FP6PLAYER(player);
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(player, 0xFFFF, 0xFFFF, 0x34, 0.0f, 0.1f);
}

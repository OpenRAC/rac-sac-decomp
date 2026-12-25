/* Begin__9GetHitAir -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the airborne hit reaction: sets the player's fall value for it, then
 * starts the common hit reaction.
 */

typedef struct PLAYER {
    char pad_00[0xB0];
    float unk_B0;                   /* 0xB0 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct GetHitAir {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} GetHitAir;

extern void Begin__6GetHit(void *self);

void Begin__9GetHitAir(GetHitAir *self)
{
    PLAYER *player = self->machine->player;

    player->unk_B0 = 0.03f;
    Begin__6GetHit(self);
}

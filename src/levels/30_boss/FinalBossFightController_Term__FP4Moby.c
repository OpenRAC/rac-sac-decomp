struct Player;
struct Moby;
extern struct Player *D_L30_26C4B8;
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(struct Player *player, int enabled);

void FinalBossFightController_Term__FP4Moby(struct Moby *controller)
{
    PLAYER_SetAlwaysStrafe__FP6PLAYERb(D_L30_26C4B8, 0);
}

struct Player;
struct Moby;
extern struct Player *D_L11_296E90;
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(struct Player *player, int enabled);

void JackFightController_Term__FP4Moby(struct Moby *controller)
{
    PLAYER_SetAlwaysStrafe__FP6PLAYERb(D_L11_296E90, 0);
}

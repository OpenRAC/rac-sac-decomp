/* Forward object disposal with all three options enabled. */

struct Moby;
extern void MOBY_DestroyMoby__FP4MobybN21(
    struct Moby *object, int first, int second, int third);

void Lvl01TankShot_Vaporize__FP4Moby(struct Moby *object)
{
    MOBY_DestroyMoby__FP4MobybN21(object, 1, 1, 1);
}

/* HenchbotShared_IsValidAnimMoveFrame__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the henchbot may move at the current moment of its animation:
 * always, except outside the stepping part of animation 3.
 */

typedef struct Moby Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

int HenchbotShared_IsValidAnimMoveFrame__FP4Moby(Moby *moby)
{
    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 3) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time < 5.0f / 30.0f || time > 17.0f / 30.0f)
            return 0;
    }
    return 1;
}

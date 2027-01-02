/* GadgetBot_UpdateRunAnim__FP4Mobyff -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses the animation of a gadget bot from its speed: idle below the given
 * limit, then walking, whose rate follows the speed, then running.
 * The original code adds zero to the walking rate.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *self);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *self, unsigned int anim, float time);

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *self, float speed, float minSpeed)
{
    if (speed >= minSpeed) {
        if (speed <= 8.0f / 50.0f) {
            if (MOBY_GetMobyAnim__FPC4Moby(self) != 5)
                MOBY_SnapMobyAnim__FP4MobyUif(self, 5, 0.0f);
            self->anim->rate = Lerp(0.0f, 1.0f, speed * (1.0f / (8.0f / 50.0f)));
        } else {
            if (MOBY_GetMobyAnim__FPC4Moby(self) != 6)
                MOBY_SnapMobyAnim__FP4MobyUif(self, 6, 0.0f);
        }
    } else {
        if (MOBY_GetMobyAnim__FPC4Moby(self) != 3)
            MOBY_SnapMobyAnim__FP4MobyUif(self, 3, 0.0f);
    }
}

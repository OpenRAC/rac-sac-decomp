/* PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fourth strafe animation when the given one is playing, otherwise lets the
 * general strafe code choose one from the direction of the player.
 */

typedef struct Moby Moby;

typedef struct {
    unsigned int anims[4];
} StrafeAnimations;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_000[0xF8];
    VEC4 direction; /* 0x0F8 */
    char pad_108[0x158];
    Moby *moby; /* 0x260 */
    char pad_264[0x158];
    unsigned int strafeAnim; /* 0x3BC */
} PLAYER;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void func_L01_180650(PLAYER *player, const VEC4 *direction, const StrafeAnimations *anims);

void PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi(PLAYER *self, const StrafeAnimations *anims, unsigned int first)
{
    if (self->strafeAnim == first) {
        self->strafeAnim = anims->anims[3];
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, self->strafeAnim, 0.15f, 0, 1, 0.0f);
    } else {
        func_L01_180650(self, &self->direction, anims);
    }
}

/* KudzuTentacle_Slap__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the slap animation of a tentacle, unless it is slapping already.
 */

typedef struct TentacleState {
    float scale; /* 0x00 */
    float invScale; /* 0x04 */
    unsigned char unk_08; /* 0x08 */
    unsigned char sphereNear; /* 0x09 */
} TentacleState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    TentacleState *state; /* 0x58 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void KudzuTentacle_Slap__FP4Moby(Moby *self)
{
    TentacleState *state = self->state;

    if (self->mode != 2) {
        self->phase = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
        self->mode = 2;
        state->unk_08 = 0;
        state->sphereNear = 0;
    }
}

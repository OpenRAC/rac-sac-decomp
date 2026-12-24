/* JackOfAllTrades_UpdateMoveAnim__FP4Moby19JackOfAllTradesMove -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends to the animation of the given move. Between two move animations the time in the
 * cycle is kept. Move 0 assigns the current animation again, as the retail code does.
 */

typedef enum JackOfAllTradesMove {
    JOAT_MOVE_0,
    JOAT_MOVE_1,
    JOAT_MOVE_2,
    JOAT_MOVE_3,
    JOAT_MOVE_4,
    JOAT_MOVE_5
} JackOfAllTradesMove;

typedef struct JackData {
    char pad_00[0x120];
    unsigned int anim;          /* 0x120 */
} JackData;

typedef struct Moby {
    char pad_00[0x58];
    JackData *state;            /* 0x58 */
} Moby;

extern int ANIM_IsBlending__FP4Moby(Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void BlendAnim(Moby *moby, unsigned int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

void JackOfAllTrades_UpdateMoveAnim__FP4Moby19JackOfAllTradesMove(Moby *self, JackOfAllTradesMove move)
{
    JackData *state = self->state;

    if (!ANIM_IsBlending__FP4Moby(self)) {
        unsigned int anim = state->anim;

        switch (move) {
        case JOAT_MOVE_3:
            anim = 1;
            break;
        case JOAT_MOVE_4:
            anim = 2;
            break;
        case JOAT_MOVE_1:
            anim = 3;
            break;
        case JOAT_MOVE_2:
            anim = 4;
            break;
        case JOAT_MOVE_5:
            anim = 5;
            break;
        case JOAT_MOVE_0:
            anim = state->anim;
            break;
        }
        if (anim != state->anim) {
            if (state->anim < 1 || state->anim > 5) {
                BlendAnim(self, anim, 0.15f);
            } else {
                float time = MOBY_GetMobyAnimTime__FPC4Moby(self);

                state->anim = anim;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, 0.25f, 1, 1, time);
            }
        }
    }
}

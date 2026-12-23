/* ExpatPedestrian_ChangeSubstate__FP4MobyUi -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the pedestrian to another substate: starts its animation and resets the
 * timers or the rotation that the substate works with.
 */

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct PedestrianState {
    char pad_00[0x58];
    QUAT rotation;                  /* 0x58 */
    char pad_68[4];
    int field_6C;                   /* 0x6C */
    int field_70;                   /* 0x70 */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[1];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    PedestrianState *state;         /* 0x58 */
} Moby;

extern const QUAT D_L17_0032CDA0;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                                        int restart, int loop, float start);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

void ExpatPedestrian_ChangeSubstate__FP4MobyUi(Moby *self, unsigned int substate)
{
    PedestrianState *state = self->state;

    self->phase = substate;
    switch (self->phase) {
    case 0:
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 1:
        state->field_70 = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xB, 0.1f, 0, 1, 0.0f);
        self->anim->speed = RandomRange(1.8f, 2.2f);
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xC, 0.1f, 0, 1, 0.0f);
        state->field_6C = 0;
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xD, 0.1f, 0, 1, 0.0f);
        state->rotation = D_L17_0032CDA0;
        break;
    }
}

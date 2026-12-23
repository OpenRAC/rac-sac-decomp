/* Hypershot_Update__FP4Mobyf -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the hypershot to its idle animation, counts down its delay and,
 * once it is ready, looks for a grapple target and draws the reticle on it.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct RATCHET {
    char pad_00[0x94];
    unsigned int flags; /* 0x94 */
} RATCHET;

typedef struct Reticle {
    int field_00;
} Reticle;

typedef struct HypershotState {
    RATCHET *owner;  /* 0x00 */
    void *target;    /* 0x04 */
    float delay;     /* 0x08 */
    int waiting;     /* 0x0C */
    Reticle reticle; /* 0x10 */
} HypershotState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;    /* 0x45 */
    char pad_46[0x12];
    HypershotState *state; /* 0x58 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42; /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void *HOOKSHOT_FindNearPlayer__FP7RATCHETb(RATCHET *self, int flag);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const void *moby, VEC3 *out, int predict, int useBone);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int flags, float scale);

void Hypershot_Update__FP4Mobyf(Moby *self, float dt)
{
    HypershotState *state = self->state;
    RATCHET *owner = state->owner;
    VEC3 pos;

    if (self->mode == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.1f, 0, 1, 0.0f);
        self->mode = 0;
    }

    if (state->delay != 0.0f) {
        state->target = 0;
        if (state->waiting) {
            if ((owner->flags & 0x40) || (pGV->field_42 && (owner->flags & 0x200))) {
                return;
            }
            state->waiting = 0;
        }
        state->delay -= dt;
        if (state->delay <= 0.0f) {
            state->delay = 0.0f;
        }
    } else {
        state->target = HOOKSHOT_FindNearPlayer__FP7RATCHETb(owner, 1);
        if (state->target) {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &pos, 1, 0);
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, &pos, 0, 1.0f);
        }
    }
}

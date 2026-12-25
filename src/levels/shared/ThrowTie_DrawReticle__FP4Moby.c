/* ThrowTie_DrawReticle__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lock-on reticle over the current target of the tie, with a second
 * reticle for one type of target. Both branches hold the same two calls, each
 * for its own reticle, as the original does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int hash;                      /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    struct TieState *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct TieState {
    PLAYER *player;                         /* 0x000 */
    char pad_04[0x154];
    Moby *target;                           /* 0x158 */
    char pad_15C[0x18];
    Reticle reticle;                        /* 0x174 */
    Reticle lockReticle;                    /* 0x19C */
} TieState;

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *self, int enabled, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *self, const VEC3 *pos, int layer, float scale);

void ThrowTie_DrawReticle__FP4Moby(Moby *self)
{
    TieState *state = self->state;
    Moby *target = state->target;
    PLAYER *player = state->player;
    VEC3 pos;

    if (target != 0 && target != player->moby && !(target->flags & 8)) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &pos, 1, 0);
        if (target->type->hash == 0xFC740AA3) {
            Reticle *reticle = &state->lockReticle;

            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(reticle, 1, target, 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(reticle, &pos, 0, 1.0f);
        } else {
            Reticle *reticle = &state->reticle;

            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(reticle, 1, target, 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(reticle, &pos, 0, 1.0f);
        }
    }
}

/* ExplosiveBee_ConsiderTarget__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses what a bee does next: it goes for the target it was given while this is
 * valid; a bee of kind 3 looks for a projectile near the player instead.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BeeState {
    char pad_00[0x18];
    int targetKind;                 /* 0x18, -1 for none */
    char pad_1C[0x38];
    int targetType;                 /* 0x54 */
    char pad_58[0x58];
    int kind;                       /* 0xB0 */
} BeeState;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BeeState *state;                /* 0x58 */
} Moby;

typedef struct ActivePlayer {
    Moby *moby;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;

extern int ExplosiveBee_VerifyTarget__FP4Moby(Moby *self);
extern void ExplosiveBee_ClearTarget__FP4Moby(Moby *self);
extern void ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType(Moby *self, Moby *target, int type);
extern int PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby(const VEC3 *center, float radius, Moby *owner);
extern Moby *PROJECTILE_FindClosestProjectileInSphere__FPC4VEC3fP4Moby(const VEC3 *center, float radius, Moby *owner);

static __inline__ const VEC3 *GetPosition(const Moby *moby)
{
    return &moby->pos;
}

static __inline__ int HasTarget(const BeeState *state)
{
    return state->targetKind != -1;
}

void ExplosiveBee_ConsiderTarget__FP4Moby(Moby *self)
{
    BeeState *state = self->state;

    if (HasTarget(state)) {
        if (state->targetType != 0 && ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            if (state->targetType == 1) {
                self->mode = 9;
                return;
            }
            if (state->targetType == 2) {
                self->mode = 5;
                return;
            }
        }
        ExplosiveBee_ClearTarget__FP4Moby(self);
        self->mode = 1;
    } else if (state->kind == 3) {
        const VEC3 *center = GetPosition(g_pActivePlayer.moby);

        if (PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby(center, 5.0f, 0)) {
            Moby *projectile = PROJECTILE_FindClosestProjectileInSphere__FPC4VEC3fP4Moby(center, 5.0f, 0);

            if (projectile != 0 && projectile->type->category == 9) {
                ExplosiveBee_SetTarget__FP4MobyT017BeeMineTargetType(self, projectile, 3);
                self->mode = 7;
            }
        }
    }
}

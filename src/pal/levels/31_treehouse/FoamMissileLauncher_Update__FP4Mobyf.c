/* FoamMissileLauncher_Update__FP4Mobyf -- 536 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Loads the three missiles at first, then keeps the launcher turned towards the game
 * target and fires one missile every few seconds while the target is in the trigger.
 * The parameter dt is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Trigger Trigger;

typedef struct LauncherParams {
    Trigger *trigger; /* 0x00 */
} LauncherParams;

struct Moby;

typedef struct LauncherState {
    struct Moby *missiles[3]; /* 0x00 */
} LauncherState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    LauncherParams *params; /* 0x54 */
    LauncherState *state;   /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
    char pad_74[0x2];
    unsigned char drawDistance; /* 0x76 */
} Moby;

extern const VEC3 G_AtVector;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern void FoamMissileLauncher_PlaceMissiles__FP4Moby(Moby *moby);
extern void FoamMissile_Launch__FP4Moby(Moby *moby);

/* Gives a level direction the length one, or the given direction when it is too short. */
static __inline__ void NormalizeXZ(VEC4 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->z * v->z;

    if (lengthSquared < 9.53674316e-07f) {
        v->x = fallback->x;
        v->z = fallback->z;
    } else {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void FoamMissileLauncher_Update__FP4Mobyf(Moby *self, float dt)
{
    LauncherParams *params = self->params;
    LauncherState *state = self->state;

    if (self->mode == 0) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            state->missiles[i] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCF0BA706, 0xCF0BA706, &self->matrix, 0);
            if (state->missiles[i] == 0) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
        FoamMissileLauncher_PlaceMissiles__FP4Moby(self);
        self->drawDistance = 45;
        self->mode = 1;
    } else if (self->mode == 1) {
        const VEC3 *target = GAMETARGET_GetTargetPos__Fv();
        VEC4 *up = &self->matrix.up;

        up->x = target->x - self->matrix.pos.x;
        up->z = target->z - self->matrix.pos.z;
        NormalizeXZ(up, &G_AtVector);
        self->matrix.right.x = self->matrix.up.z;
        self->matrix.right.z = -self->matrix.up.x;
        FoamMissileLauncher_PlaceMissiles__FP4Moby(self);
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 5.0f && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                if (state->missiles[i] != 0) {
                    FoamMissile_Launch__FP4Moby(state->missiles[i]);
                    state->missiles[i] = 0;
                    self->timer = 0.0f;
                    break;
                }
            }
        }
    }
}

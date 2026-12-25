/* FireProjectile__22Doppleganger_FireLaserPC4VEC3P4VEC3 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a laser shot along the aim direction, first turning it towards the forward
 * direction when the angle between them is too wide, and restarts the attack delay
 * when the shot was launched.
 * The fourth component of the direction is set to zero but never read; the retail
 * code performs this store too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Doppleganger_Attack {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} Doppleganger_Attack;

typedef struct DopplegangerState {
    char pad_00[0x19C];
    Doppleganger_Attack attack;     /* 0x19C */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    char pad_30[0x28];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_FireLaser {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_FireLaser;

extern float D_L19_003BB4FC;

extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int flag);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);
extern Moby *DopplegangerShot_Spawn__FP4MobyPC4VEC3T1(Moby *moby, const VEC3 *pos, const VEC3 *dir);
extern void IHaveAttacked__19Doppleganger_Attack(Doppleganger_Attack *attack);

void FireProjectile__22Doppleganger_FireLaserPC4VEC3P4VEC3(Doppleganger_FireLaser *self, const VEC3 *pos, VEC3 *aim)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;
    VEC4 dir;

    dir.x = aim->x;
    dir.y = aim->y;
    dir.z = aim->z;
    dir.w = 0.0f;
    if (VEC_AngleBetweenVectors__FPC4VEC3T0b((const VEC3 *)&moby->forward, aim, 0) > D_L19_003BB4FC)
        VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&dir, &moby->forward, &dir, D_L19_003BB4FC);
    if (DopplegangerShot_Spawn__FP4MobyPC4VEC3T1(moby, pos, (const VEC3 *)&dir))
        IHaveAttacked__19Doppleganger_Attack(&state->attack);
}

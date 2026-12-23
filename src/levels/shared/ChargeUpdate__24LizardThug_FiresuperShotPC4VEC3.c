/* ChargeUpdate__24LizardThug_FiresuperShotPC4VEC3 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the glow of the charging super shot at its muzzle and alerts the homing
 * beacon the lizard thug has thrown.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
} STREAK_SphereEmitter;

struct Moby;

typedef struct ThugState {
    char pad_00[0xA4];
    struct Moby *beacon;            /* 0xA4 */
} ThugState;

typedef struct Moby {
    char pad_00[0x58];
    ThugState *state;               /* 0x58 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} BehaviorOwner;

typedef struct FireSuperShot {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
} FireSuperShot;

extern STREAK_SphereEmitter D_L03_00294BA8;
extern int D_L03_00294B74;          /* the charge's particle system */

extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter,
                                                        int count, float time, float step);
extern void ArenaLizardThugHomingBeacon_AlertShot__FP4Moby(Moby *beacon);

void ChargeUpdate__24LizardThug_FiresuperShotPC4VEC3(FireSuperShot *self, const VEC3 *position)
{
    Moby *beacon;

    D_L03_00294BA8.center.x = position->x;
    D_L03_00294BA8.center.y = position->y;
    D_L03_00294BA8.center.z = position->z;
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_00294B74, &D_L03_00294BA8, 5, 0.0f, 0.0f);
    beacon = self->owner->moby->state->beacon;
    if (beacon != 0)
        ArenaLizardThugHomingBeacon_AlertShot__FP4Moby(beacon);
}

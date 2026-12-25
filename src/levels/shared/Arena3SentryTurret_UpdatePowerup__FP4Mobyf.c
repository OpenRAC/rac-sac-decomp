/* Arena3SentryTurret_UpdatePowerup__FP4Mobyf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the turret: level for the direct weapons, straight up for the missiles and the
 * poison clouds. Returns true once it faces that way.
 */

typedef struct TurretState {
    char pad_00[0x4C];
    int projectileType;             /* 0x4C */
    char pad_50[8];
    float targetPitch;              /* 0x58 */
    float targetYaw;                /* 0x5C */
} TurretState;

typedef struct Moby {
    char pad_00[0x58];
    TurretState *state;             /* 0x58 */
} Moby;

extern int Arena3SentryTurret_UpdateFacing__FP4Mobyf(Moby *self, float dt);

int Arena3SentryTurret_UpdatePowerup__FP4Mobyf(Moby *self, float dt)
{
    TurretState *state = self->state;
    float pitch = 0.0f;

    if (state->projectileType != 0 && state->projectileType != 2)
        pitch = 1.57079637f;
    state->targetYaw = 0.0f;
    state->targetPitch = pitch;
    return Arena3SentryTurret_UpdateFacing__FP4Mobyf(self, dt);
}

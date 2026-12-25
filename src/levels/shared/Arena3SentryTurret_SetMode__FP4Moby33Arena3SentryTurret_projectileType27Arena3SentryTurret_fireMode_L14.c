/* Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses what the turret shoots and how; a turret that is on is restarted first.
 */

typedef struct TurretState {
    char pad_00[0x48];
    int fireMode;                   /* 0x48 */
    int projectileType;             /* 0x4C */
} TurretState;

typedef struct Moby {
    char pad_00[0x58];
    TurretState *state;             /* 0x58 */
} Moby;

extern int Arena3SentryTurret_IsOn__FP4Moby(Moby *self);
extern void Arena3SentryTurret_TurnOff__FP4Moby(Moby *self);
extern void Arena3SentryTurret_TurnOn__FP4Moby(Moby *self);

void Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(Moby *self, int projectileType, int fireMode)
{
    TurretState *state = self->state;

    if (Arena3SentryTurret_IsOn__FP4Moby(self)) {
        Arena3SentryTurret_TurnOff__FP4Moby(self);
        Arena3SentryTurret_TurnOn__FP4Moby(self);
    }
    state->fireMode = fireMode;
    state->projectileType = projectileType;
}

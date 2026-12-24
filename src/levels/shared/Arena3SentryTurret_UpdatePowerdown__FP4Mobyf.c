/* Arena3SentryTurret_UpdatePowerdown__FP4Mobyf -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers the turret and, once it faces down, reports true when its delay has run out.
 * A turret that is off instead reports whether it was switched on.
 */

typedef struct TurretState {
    char pad_00[0x58];
    float targetPitch;              /* 0x58 */
    float targetYaw;                /* 0x5C */
    struct Moby *target;            /* 0x60 */
    char pad_64[0xB4];
    unsigned char on;               /* 0x118 */
} TurretState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    TurretState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern int G_levelId;

extern int Arena3SentryTurret_UpdateFacing__FP4Mobyf(Moby *self, float dt);

int Arena3SentryTurret_UpdatePowerdown__FP4Mobyf(Moby *self, float dt)
{
    TurretState *state = self->state;

    if (self->mode == 0)
        return state->on;
    if (state->target != 0 && G_levelId != 25)
        state->on = 1;
    state->targetPitch = -(10.0f * 3.14159274f / 180.0f);
    state->targetYaw = 0.0f;
    if (!Arena3SentryTurret_UpdateFacing__FP4Mobyf(self, dt))
        self->timer = 2.0f;
    if (self->timer <= 0.0f)
        return 1;
    return 0;
}

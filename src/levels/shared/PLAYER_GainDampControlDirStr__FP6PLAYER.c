/* PLAYER_GainDampControlDirStr__FP6PLAYER -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player towards the control direction and moves the control
 * strength towards its target. The acceleration is low when the angle
 * returned by the turn is above 20 degrees and raised when the strength has to fall.
 */

typedef struct {
    char pad_00[0x134];
    float strength;             /* 0x134 */
    float targetStrength;       /* 0x138 */
    float strengthSpeed;        /* 0x13C */
    float accel;                /* 0x140 */
    float decel;                /* 0x144 */
    float maxSpeed;             /* 0x148 */
} PLAYER;

extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *self);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);

void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *self)
{
    float angle = PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
    float accel = self->accel;

    if (angle > 0.34906587f && self->targetStrength > 0.003f) {
        accel = 0.02f;
    } else if (self->targetStrength == 0.0f) {
        accel *= 2.0f;
    } else if (self->targetStrength < self->strength) {
        accel *= 1.5f;
    }
    GU_AccelDescel__FPffT0fff(&self->strength, self->targetStrength, &self->strengthSpeed,
                              accel, self->decel, self->maxSpeed);
}

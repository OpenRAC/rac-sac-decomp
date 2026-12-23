/* Vehicle_ConfigRefresh__FP13VehicleConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the per-frame damping factors and the inverse duration of a vehicle
 * configuration from its editable values.
 */

extern float expf(float x);

typedef struct VehicleConfig {
    float drag;             /* 0x00 */
    float dragFactor;       /* 0x04 */
    float damping[3];       /* 0x08 */
    float unk_14;           /* 0x14 */
    float dampingFactor[3]; /* 0x18 */
    char pad_24[0x18];      /* 0x24 */
    int duration;           /* 0x3C */
    char pad_40[0xC];       /* 0x40 */
    float invDuration;      /* 0x4C */
} VehicleConfig;

void Vehicle_ConfigRefresh__FP13VehicleConfig(VehicleConfig *self)
{
    self->dragFactor = expf(-self->drag);
    self->dampingFactor[0] = expf(-self->damping[0]);
    self->dampingFactor[1] = expf(-self->damping[1]);
    self->dampingFactor[2] = expf(-self->damping[2]);
    self->invDuration = 1.0f / self->duration;
}

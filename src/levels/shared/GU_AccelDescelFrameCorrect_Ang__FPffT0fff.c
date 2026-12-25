/* GU_AccelDescelFrameCorrect_Ang__FPffT0fff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an angle towards its target by two steps of the damped spring.
 */

extern void GU_AccelDescel_Ang__FPffT0fff(float *position, float target, float *velocity,
    float acceleration, float damping, float limit);

void GU_AccelDescelFrameCorrect_Ang__FPffT0fff(float *position, float target, float *velocity,
    float acceleration, float damping, float limit)
{
    GU_AccelDescel_Ang__FPffT0fff(position, target, velocity, acceleration, damping, limit);
    GU_AccelDescel_Ang__FPffT0fff(position, target, velocity, acceleration, damping, limit);
}

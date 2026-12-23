/* MU_DampedSpringSetup__FP11SpringCoeffff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the four step coefficients of a critically damped spring for a
 * given angular frequency and time step.
 */

typedef struct SpringCoeff {
    float posFromPos;                       /* 0x00 */
    float posFromVel;                       /* 0x04 */
    float velFromPos;                       /* 0x08 */
    float velFromVel;                       /* 0x0C */
} SpringCoeff;

extern float expf(float x);

void MU_DampedSpringSetup__FP11SpringCoeffff(SpringCoeff *coeff, float frequency, float dt)
{
    float step = frequency * dt;
    float decay = expf(-step);

    coeff->posFromPos = (1.0f + step) * decay;
    coeff->posFromVel = decay;
    coeff->velFromPos = -step * step * decay;
    coeff->velFromVel = (1.0f - step) * decay;
}

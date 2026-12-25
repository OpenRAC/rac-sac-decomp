/* GU_Hover__FP4VEC4PfN21ffRC12SpringParamsb -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a point up or down with a sprung speed and keeps the offset travelled.
 * Returns 1 once the offset has passed the limit in the direction of travel.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SpringParams {
    float acceleration;  /* 0x00 */
    float deceleration;  /* 0x04 */
    float maxSpeed;      /* 0x08 */
} SpringParams;

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed,
                                                  float acceleration, float deceleration,
                                                  float maxSpeed);

int GU_Hover__FP4VEC4PfN21ffRC12SpringParamsb(VEC4 *pos, float *offset, float *speed,
                                              float *velocity, float targetSpeed, float limit,
                                              const SpringParams *spring, int up)
{
    if (pos != 0)
        pos->y += *speed;
    *offset += *speed;
    if (up) {
        GU_AccelDescelFrameCorrect__FPffT0fff(speed, targetSpeed, velocity, spring->acceleration,
                                              spring->deceleration, spring->maxSpeed);
        if (*offset > limit)
            return 1;
    } else {
        GU_AccelDescelFrameCorrect__FPffT0fff(speed, -targetSpeed, velocity, spring->acceleration,
                                              spring->deceleration, spring->maxSpeed);
        if (*offset < -limit)
            return 1;
    }
    return 0;
}

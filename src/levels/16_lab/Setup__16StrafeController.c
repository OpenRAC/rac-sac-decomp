/* Setup__16StrafeController -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the velocities and timers of the strafe controller.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct StrafeController {
    char pad_00[0x1C];
    VEC2 velocity;                      /* 0x1C */
    float turnSpeed;                    /* 0x24 */
    float turnAccel;                    /* 0x28 */
    int offScreenTimer;                 /* 0x2C */
    int fireTimer;                      /* 0x30 */
    int arriveTimer;                    /* 0x34 */
    int holdFire;                       /* 0x38 */
} StrafeController;

void Setup__16StrafeController(StrafeController *self)
{
    self->velocity.x = 0.0f;
    self->velocity.y = 0.0f;
    self->turnSpeed = 0.0f;
    self->turnAccel = 0.0f;
    self->offScreenTimer = 0;
    self->fireTimer = 0;
    self->arriveTimer = 0;
    self->holdFire = 0;
}

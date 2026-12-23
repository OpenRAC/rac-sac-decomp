/* Lvl07Camera_Predict__FP4MobyP4VEC3f -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a prediction request to the camera controller owned by the moby.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VMethod {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void (*func)(void *self, VEC3 *position, float time); /* 0x4 */
} VMethod;

typedef struct CameraController {
    char pad_00[0x8];
    const VMethod *vtbl;        /* 0x8 */
} CameraController;

typedef struct Lvl07CameraState {
    char pad_00[0x190];
    CameraController *controller; /* 0x190 */
} Lvl07CameraState;

typedef struct Moby {
    char pad_00[0x58];
    Lvl07CameraState *state;    /* 0x58 */
} Moby;

void Lvl07Camera_Predict__FP4MobyP4VEC3f(Moby *self, VEC3 *position, float time)
{
    CameraController *controller = self->state->controller;
    const VMethod *method = &controller->vtbl[15];

    method->func((char *)controller + method->delta, position, time);
}

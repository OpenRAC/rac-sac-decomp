struct Vec3 {
    float x, y, z;
};

struct Camera {
    unsigned char reserved[0x30];
    struct Vec3 position;
};

struct CameraMachine {
    unsigned char reserved[0x10];
    const struct Camera *camera;
};

struct CameraState {
    unsigned char reserved[4];
    const struct CameraMachine *machine;
};

void Predict__25Lvl07Camera_CapturedClankP4VEC3f(const struct CameraState *state, struct Vec3 *output, float elapsed)
{
    const struct Camera *camera = state->machine->camera;
    const struct Vec3 *position = &camera->position;

    output->x = camera->position.x;
    output->y = position->y;
    output->z = position->z;
}

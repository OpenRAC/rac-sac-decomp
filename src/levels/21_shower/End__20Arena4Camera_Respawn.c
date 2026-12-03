struct CameraVtable {
    unsigned char prefix[0x10];
    short adjustment;
    void (*end_transition)(void *camera, int code, int value);
};

struct Camera {
    unsigned char prefix[4];
    const struct CameraVtable *vtable;
    unsigned char reserved_08[4];
    unsigned int pending;
    unsigned char reserved_10[0x44];
    unsigned char ended;
};

struct Arena {
    unsigned char prefix[0x58];
    struct Camera *camera;
};

struct StateMachine {
    unsigned char prefix[0x10];
    struct Arena *arena;
};

struct RespawnState {
    unsigned char prefix[4];
    struct StateMachine *machine;
};

void End__20Arena4Camera_Respawn(struct RespawnState *state)
{
    struct Camera *camera = state->machine->arena->camera;
    const struct CameraVtable *vtable = camera->vtable;

    vtable->end_transition((unsigned char *)camera + vtable->adjustment, -9, 0);
    camera->pending = 0;
    camera->ended = 1;
}

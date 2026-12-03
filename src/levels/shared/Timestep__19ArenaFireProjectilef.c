struct Vec3 {
    float x, y, z;
};

struct Moby {
    unsigned char reserved[0x30];
    struct Vec3 position;
};

struct StateMachine {
    unsigned char reserved[0x10];
    const struct Moby *actor;
};

struct ArenaBehavior {
    unsigned char reserved_00[4];
    const struct StateMachine *machine;
    unsigned char reserved_08[0x10];
    float remaining;
    float offscreen_time;
};

extern void CountdownTimer__13ArenaBehaviorPff(struct ArenaBehavior *behavior, float *timer, float elapsed);
extern void CountUpTimer__13ArenaBehaviorPff(struct ArenaBehavior *behavior, float *timer, float elapsed);
extern int GU_IsOnScreen__FPC4VEC3(const struct Vec3 *position);

void Timestep__19ArenaFireProjectilef(struct ArenaBehavior *behavior, float elapsed)
{
    CountdownTimer__13ArenaBehaviorPff(behavior, &behavior->remaining, elapsed);
    if (behavior->remaining <= 0.0f)
        behavior->remaining = 0.0f;

    CountUpTimer__13ArenaBehaviorPff(behavior, &behavior->offscreen_time, elapsed);
    if (GU_IsOnScreen__FPC4VEC3(&behavior->machine->actor->position))
        behavior->offscreen_time = 0.0f;
}

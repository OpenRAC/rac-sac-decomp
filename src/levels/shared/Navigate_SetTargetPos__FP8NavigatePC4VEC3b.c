struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(struct Navigate *navigation, const struct Vec3 *position, int require_reachable);

struct NavigateCallbacks {
    unsigned char prefix[0x8];
    NavigateCallback *set_target;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(
    struct Navigate *navigation, const struct Vec3 *position, int require_reachable)
{
    NavigateCallback *callback = navigation->callbacks->set_target;

    int status;

    if (callback == 0)
        status = 0;
    else
        status = callback(navigation, position, require_reachable);
    return status;
}

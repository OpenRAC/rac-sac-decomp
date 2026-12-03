struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(struct Navigate *navigation, struct Vec2 *target, const struct Vec4 *position);

struct NavigateCallbacks {
    unsigned char prefix[0x10];
    NavigateCallback *get_target;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(
    struct Navigate *navigation, struct Vec2 *target, const struct Vec4 *position)
{
    NavigateCallback *callback = navigation->callbacks->get_target;

    int status;

    if (callback == 0)
        status = 0;
    else
        status = callback(navigation, target, position);
    return status;
}

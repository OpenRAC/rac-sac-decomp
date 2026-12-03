struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(const struct Navigate *navigation, const struct Vec4 *position, int require_clearance, float radius);

struct NavigateCallbacks {
    NavigateCallback *is_valid;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(
    const struct Navigate *navigation, const struct Vec4 *position, int require_clearance, float radius)
{
    NavigateCallback *callback = navigation->callbacks->is_valid;

    int status;

    if (callback == 0)
        status = 0;
    else
        status = callback(navigation, position, require_clearance, radius);
    return status;
}

struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(const struct Navigate *navigation, struct Vec4 *position, unsigned char *adjusted, unsigned int flags);

struct NavigateCallbacks {
    unsigned char prefix[0x4];
    NavigateCallback *make_valid;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(
    const struct Navigate *navigation, struct Vec4 *position, unsigned char *adjusted, unsigned int flags)
{
    NavigateCallback *callback = navigation->callbacks->make_valid;

    int status;

    if (callback == 0)
        status = 0;
    else
        status = callback(navigation, position, adjusted, flags);
    return status;
}

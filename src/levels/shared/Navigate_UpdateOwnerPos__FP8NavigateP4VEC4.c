struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef void NavigateCallback(struct Navigate *navigation, struct Vec4 *position);

struct NavigateCallbacks {
    unsigned char prefix[0xC];
    NavigateCallback *update_owner;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(
    struct Navigate *navigation, struct Vec4 *position)
{
    NavigateCallback *callback = navigation->callbacks->update_owner;

    if (callback != 0)
        callback(navigation, position);
}

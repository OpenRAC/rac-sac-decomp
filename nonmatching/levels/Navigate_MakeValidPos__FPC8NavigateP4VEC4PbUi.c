/* LEVEL1.REL 0x007F10, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x007F20 (52 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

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

    if (callback == 0)
        return 0;
    return callback(navigation, position, adjusted, flags);
}

/* LEVEL1.REL 0x006A08, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x006A18 (52 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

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

    if (callback == 0)
        return 0;
    return callback(navigation, target, position);
}

/* LEVEL1.REL 0x008020, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x008030 (56 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(struct Navigate *navigation, const struct Vec3 *position, unsigned char require_reachable);

struct NavigateCallbacks {
    unsigned char prefix[0x8];
    NavigateCallback *set_target;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(
    struct Navigate *navigation, const struct Vec3 *position, unsigned char require_reachable)
{
    NavigateCallback *callback = navigation->callbacks->set_target;

    if (callback == 0)
        return 0;
    return callback(navigation, position, require_reachable);
}

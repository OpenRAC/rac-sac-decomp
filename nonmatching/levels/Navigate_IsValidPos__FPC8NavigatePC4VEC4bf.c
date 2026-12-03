/* LEVEL1.REL 0x007E00, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x007E10 (56 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Navigate;
struct Vec2;
struct Vec3;
struct Vec4;

typedef int NavigateCallback(const struct Navigate *navigation, const struct Vec4 *position, unsigned char require_clearance, float radius);

struct NavigateCallbacks {
    NavigateCallback *is_valid;
};

struct Navigate {
    unsigned char prefix[0x28];
    const struct NavigateCallbacks *callbacks;
};

int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(
    const struct Navigate *navigation, const struct Vec4 *position, unsigned char require_clearance, float radius)
{
    NavigateCallback *callback = navigation->callbacks->is_valid;

    if (callback == 0)
        return 0;
    return callback(navigation, position, require_clearance, radius);
}

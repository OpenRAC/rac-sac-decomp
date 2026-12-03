/* LEVEL1.REL 0x0CF5E8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0CF5EA (36 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Vec2 {
    float x, y;
};

struct EnemySlot {
    unsigned char reserved_00[4];
    const struct Vec2 *position;
    unsigned char reserved_08[0x18];
};

struct Moby {
    unsigned char reserved[0x58];
    const struct EnemySlot *slots;
};

void EnemyController_GetRangedPos__FP4MobyUiP4VEC2(const struct Moby *moby, unsigned int index, struct Vec2 *output)
{
    const struct Vec2 *position = moby->slots[index].position;

    output->x = position->x;
    output->y = position->y;
}

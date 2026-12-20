/* TestKey__11ApeInputMgri -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a keyboard key: bit 0 is set while it is held, bit 1 when its
 * state changed since the previous update.
 */

struct ApeKeyState {
    char pad_00[0x10];
    unsigned int current[8];    /* 0x10 */
    unsigned int previous[8];   /* 0x30 */
};

extern struct ApeKeyState D_FE_00248058;

int TestKey__11ApeInputMgri(int key)
{
    int word = key / 32;
    unsigned int bit = 1 << (key & 0x1F);
    unsigned int current = D_FE_00248058.current[word];
    int result = (current & bit) != 0;

    if ((current ^ D_FE_00248058.previous[word]) & bit) {
        result |= 2;
    }
    return result;
}

/* func_L01_1825A0 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows or hides the player's moby, records the state in the player's
 * flags and applies it to the gun mobies as well.
 */

typedef struct Moby {
    char pad_00[0x74];
    unsigned short drawFlags;                             /* 0x74 */
} Moby;

typedef struct PLAYER {
    char pad_000[0xA8];
    unsigned short meshGroups;                            /* 0x0A8 */
    char pad_0AA[0x1B6];
    Moby *moby;                                           /* 0x260 */
    unsigned int flags_00 : 18;                           /* 0x264 */
    unsigned int hidden : 1;
    unsigned int flags_19 : 13;
    char pad_268[0x444];
    unsigned int flags6AC_00 : 4;                         /* 0x6AC */
    unsigned int meshHidden : 1;
    unsigned int flags6AC_05 : 27;
} PLAYER;

extern void func_L01_1820C0(PLAYER *self, int visible);

void func_L01_1825A0(PLAYER *self, int visible)
{
    self->meshHidden = visible ^ 1;
    if (visible) {
        self->hidden = 0;
        self->moby->drawFlags = self->meshGroups;
    } else {
        self->hidden = 1;
        self->moby->drawFlags = 0xFFFF;
    }
    func_L01_1820C0(self, visible);
}

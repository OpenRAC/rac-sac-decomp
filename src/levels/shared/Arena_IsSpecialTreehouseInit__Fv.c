/* Arena_IsSpecialTreehouseInit__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the arena is set up for its sixth challenge, the treehouse one,
 * without a challenge being restarted.
 */

typedef struct ArenaChallenge {
    char pad_00[0x28];
    int index;                  /* 0x28 */
    char pad_2C[0xC];
    unsigned char inChallenge;  /* 0x38 */
} ArenaChallenge;

extern ArenaChallenge D_L01_002541B8;
extern unsigned char D_L01_00254B28;

/* A truth value of one byte. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

int Arena_IsSpecialTreehouseInit__Fv(void)
{
    Bool8 special;

    special.value = 0;
    if (D_L01_002541B8.index == 5 && D_L01_00254B28) {
        special.value = !D_L01_002541B8.inChallenge;
    }
    return special.value;
}

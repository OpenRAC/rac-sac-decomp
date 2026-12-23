/* SelectedSPHeroSkinID__F8PLR_TYPE -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the skin chosen for a playable character, or the character's own look when none
 * was chosen.
 */

/* Saved record of one playable character. */
typedef struct PlayerRecord {
    signed char skin;               /* 0x00 */
    char pad_01[3];
    int unk_04[12];                 /* 0x04 */
} PlayerRecord;

typedef struct GlobalVars {
    char pad_00000[0x19900];
    PlayerRecord players[4];        /* 0x19900 */
    char pad_199D0[4];
    unsigned int seenSkins;         /* 0x199D4 */
} GlobalVars;

extern GlobalVars *pGV;

int SelectedSPHeroSkinID__F8PLR_TYPE(int type)
{
    int skin = pGV->players[type].skin;

    if (skin == 0) {
        switch (type) {
        case 2:
            return 18;
        case 3:
            return 22;
        case 0:
            return 1;
        case 1:
            return 11;
        default:
            skin = 11;
            break;
        }
    }
    return skin;
}

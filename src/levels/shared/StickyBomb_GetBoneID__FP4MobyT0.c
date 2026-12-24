/* StickyBomb_GetBoneID__FP4MobyT0 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bone of the target a sticky bomb hangs from; it depends on the
 * type of the target and, for two of them, on the mode of the bomb.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct StickyBombContent {
    char pad_00[0x0C];
    struct Moby *bomb;          /* 0x0C */
} StickyBombContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44;
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    StickyBombContent *state;   /* 0x58 */
} Moby;

int StickyBomb_GetBoneID__FP4MobyT0(Moby *target, Moby *bomb)
{
    StickyBombContent *content = bomb->state;

    switch (target->type->id) {
    case 0x63991936:
        if (content->bomb->mode == 0) {
            return 9;
        }
        if (content->bomb->mode == 1) {
            return 11;
        }
        return 3;
    case 0x474327CE:
        return 5;
    case 0xD12DFA65:
        return 9;
    case 0x8C087747:
    case 0x85FDADD9:
        return 20;
    case 0xD4F39797:
        if (content->bomb->mode == 0) {
            return 10;
        }
        if (content->bomb->mode == 1) {
            return 11;
        }
        return 8;
    case 0xB69D5A62:
    case 0x964444D5:
        return 2;
    }
    return 0;
}

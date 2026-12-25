/* HoloMonocle_GetEnemyIndex__FP4MobyPUi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks a moby up in the table of enemies the monocle knows, by the signatures of
 * its type and of its form. Returns the row, or -1, and writes the matching variant.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int signature;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int signature;         /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct EnemyVariant {
    unsigned int type;              /* 0x00 */
    unsigned int form;              /* 0x04 */
} EnemyVariant;

typedef struct MonocleEnemyInfo {
    EnemyVariant variants[4];       /* 0x00 */
    char pad_20[0x160];
} MonocleEnemyInfo;

extern const MonocleEnemyInfo D_L01_003ACEB8[32];

int HoloMonocle_GetEnemyIndex__FP4MobyPUi(Moby *moby, unsigned int *variant)
{
    unsigned int type = moby->type->signature;
    unsigned int form = moby->type->forms[moby->form].signature;
    const MonocleEnemyInfo *info = D_L01_003ACEB8;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 32; i++, info++) {
        for (j = 0; j < 4; j++) {
            if (info->variants[j].type == type || (j == 0 && type == 0xA474C282)) {
                if (info->variants[j].form == form) {
                    if (variant != 0) {
                        *variant = j;
                    }
                    return i;
                }
            }
        }
    }
    return -1;
}

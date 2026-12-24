/* func_0015D730 -- 132 bytes.
 *
 * A function of the boot executable at 0x0015D730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Points D_001B7E90 at the block at 0x38 of the global structure on first use
 * and fills in the default values of that block when it is still empty.
 * Returns 0.
 * Follows init_mparams of Doug Lea's malloc (dlmalloc) 2.8, which its author
 * released to the public domain.
 */

typedef struct Settings {
    unsigned int unk_00; /* 0x00 */
    int unk_04;          /* 0x04 */
    int unk_08;          /* 0x08 */
    unsigned int unk_0C; /* 0x0C */
    int unk_10;          /* 0x10 */
    int unk_14;          /* 0x14 */
} Settings;
typedef struct Globals {
    char pad_00[0x38];
    Settings settings; /* 0x38 */
} Globals;

extern Globals *D_001B7E50;
extern Settings *D_001B7E90;
extern int D_0028A1C4;

static __inline__ void SetFirst(Settings *settings, unsigned int value)
{
    if (settings->unk_00 == 0) {
        settings->unk_00 = value;
        D_0028A1C4 = settings->unk_14;
    }
}

int func_0015D730(void)
{
    Settings *settings;

    if (D_001B7E90) return 0;
    settings = &D_001B7E50->settings;
    D_001B7E90 = settings;
    if (settings->unk_04 == 0) {
        settings->unk_0C = 0xFFFFFFFF;
        settings->unk_10 = 0x200000;
        settings->unk_14 = 4;
        SetFirst(settings, 0x58585858);
        D_001B7E90->unk_04 = 0x1000;
        D_001B7E90->unk_08 = 0x10000;
    }
    return 0;
}

/* MobyColor_AddColor__FP4MobyUibT2 -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a moby an extra colour. A moby that already has one gets the saturated
 * sum when mixing is allowed, otherwise the new colour replaces it; a moby
 * without one is added to the list of coloured mobys.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int unk_64_0 : 6;      /* 0x64 */
    unsigned int colorReplace : 1;
    unsigned int colorAdd : 1;
    unsigned int unk_64_8 : 24;
    unsigned int extraColor;        /* 0x68 */
} Moby;

typedef struct MobyColorData {
    Moby *moby;                     /* 0x00 */
    unsigned char fixed;            /* 0x04 */
} MobyColorData;

typedef struct MobyColorCount {
    unsigned int count;             /* 0x00 */
} MobyColorCount;

extern MobyColorCount D_L01_0026CDC4;
extern MobyColorData D_L01_003B2D80[];

extern MobyColorData *MobyColor_FindData__FP4Moby(Moby *moby);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int AddChannel(unsigned int a, unsigned int b)
{
    unsigned int sum = a + b;
    unsigned int limit = 255;

    return *Min(&sum, &limit);
}

static __inline__ unsigned int AddColors(unsigned int a, unsigned int b)
{
    unsigned int red = AddChannel(a & 0xFF, b & 0xFF);
    unsigned int green = AddChannel((a >> 8) & 0xFF, (b >> 8) & 0xFF);
    unsigned int blue = AddChannel((a >> 16) & 0xFF, (b >> 16) & 0xFF);
    unsigned int alpha = AddChannel(a >> 24, b >> 24);
    unsigned int color = (alpha << 24) | (blue << 16);

    return color | (green << 8) | red;
}

static __inline__ void SetColor(Moby *moby, unsigned int color, int add)
{
    moby->extraColor = color;
    moby->colorReplace = add ^ 1;
    moby->colorAdd = add;
}

void MobyColor_AddColor__FP4MobyUibT2(Moby *moby, unsigned int color, int fixed, int add)
{
    MobyColorData *data = MobyColor_FindData__FP4Moby(moby);

    if (data != 0) {
        if (!data->fixed && (!fixed || add)) {
            SetColor(moby, AddColors(moby->extraColor, color), add);
        } else {
            data->fixed = 1;
            SetColor(moby, color, add);
        }
    } else {
        MobyColorData *entry;

        SetColor(moby, color, add);
        entry = &D_L01_003B2D80[D_L01_0026CDC4.count];
        entry->moby = moby;
        entry->fixed = (fixed != 0) | (add != 0);
        D_L01_0026CDC4.count++;
    }
}

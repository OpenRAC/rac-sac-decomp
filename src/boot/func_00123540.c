/* func_00123540 -- 1544 bytes.
 *
 * A function of the boot executable at 0x00123540; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the tables that convert video frames to RGB. Sets the channel
 * shifts of the packed output format, builds the luma and clamp tables when
 * the format or key changes, and builds the four chroma tables once.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/YUV_init.c.
 */

typedef struct {
    int value;
    /* Each channel shift occupies its own eight-byte data slot. */
    unsigned char padding[4];
} ChannelShift;

typedef struct { ChannelShift slots[6]; } ChannelShifts;

extern ChannelShifts yuv_channel_shifts __asm__("D_001B7840");
extern int D_001B7874, D_001B7878;
extern int yuv_tables_ready __asm__("D_001B787C");

/* The table pointers are the only members of small records, so the loops read
 * them again after each store.
 */
typedef struct { int *p; } PtrBox;
typedef struct { int **p; } PtrPtrBox;
extern PtrBox YT __asm__("D_001B67E0");
extern PtrPtrBox CY __asm__("D_001B67F0");
extern PtrBox CT __asm__("D_001B67F4");
extern PtrBox BR __asm__("D_001B67E4");
extern PtrBox BG __asm__("D_001B67E8");
extern PtrBox BB __asm__("D_001B67EC");
#define YL YT.p
#define YR BR.p
#define YG BG.p
#define YB BB.p
extern int D_001B6840[4][256];

extern void func_00121C88(void *result, unsigned int bytes);
extern void *func_00121DD8(unsigned int bytes);

void func_00123540(int format)
{
    int color_key = D_001B7874;
    int luma_key = D_001B7878;
    int i, cap;

    switch (format) {
    case 8:
    case 9: {
        ChannelShift *s = yuv_channel_shifts.slots;
        s[1].value = 5;
        color_key = format;
        s[3].value = 3;
        s[0].value = 0;
        s[4].value = 3;
        s[5].value = 3;
        s[2].value = 10;
        break;
    }
    default:
        luma_key = 1;
        yuv_channel_shifts.slots[0].value = 0;
        yuv_channel_shifts.slots[3].value = 0;
        yuv_channel_shifts.slots[4].value = 0;
        yuv_channel_shifts.slots[1].value = 0;
        yuv_channel_shifts.slots[5].value = 0;
        yuv_channel_shifts.slots[2].value = 0;
    }

    if (D_001B7874 != color_key) {
        if (!YL) {
            func_00121C88(&BR.p, 0xC20);
            func_00121C88(&BG.p, 0xC20);
            func_00121C88(&BB.p, 0xC20);
            YL = func_00121DD8(0x420);
        }
        if (D_001B7874 == -1) {
            for (i = 0; i < 17; ++i)
                YL[i] = 0;
            for (i = 17; i < 235; ++i) {
                YL[i] = (i - 16) * 32173 / 32768;
            }
            for (i = 235; i < 256; ++i)
                YL[i] = 255;
        }

        for (i = 0; i < 256; ++i)
            YR[i] = 0;
        for (i = 0; i < 256; ++i)
            YR[256 + i] = (i >> yuv_channel_shifts.slots[3].value) << yuv_channel_shifts.slots[0].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[3].value)) - 1) << yuv_channel_shifts.slots[0].value;
        for (i = 0; i < 256; ++i)
            YR[512 + i] = cap;

        for (i = 0; i < 256; ++i)
            YG[i] = 0;
        for (i = 0; i < 256; ++i)
            YG[256 + i] = (i >> yuv_channel_shifts.slots[4].value) << yuv_channel_shifts.slots[1].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[4].value)) - 1) << yuv_channel_shifts.slots[1].value;
        for (i = 0; i < 256; ++i)
            YG[512 + i] = cap;

        for (i = 0; i < 256; ++i)
            YB[i] = 0;
        for (i = 0; i < 256; ++i)
            YB[256 + i] = (i >> yuv_channel_shifts.slots[5].value) << yuv_channel_shifts.slots[2].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[5].value)) - 1) << yuv_channel_shifts.slots[2].value;
        for (i = 0; i < 256; ++i)
            YB[512 + i] = cap;

        D_001B7874 = color_key;
    }

    if (D_001B7878 != luma_key) {
        if (!CT.p) {
            func_00121C88(&CY.p, 0x420);
            CT.p = func_00121DD8(0xC20);
        }
        for (i = 0; i < 256; ++i) {
            cap = ((i - 16) * 38146 + 16383) / 32768;
            CT.p[i] = 0;
            CT.p[256 + i] = i;
            CT.p[512 + i] = 255;
            CY.p[i] = CT.p + 256 + cap;
        }
        D_001B7878 = luma_key;
    }

    if (!yuv_tables_ready) {
        for (i = 0; i < 256; ++i)
            D_001B6840[1][i] = -((i - 128) * 26656 / 32768);
        for (i = 0; i < 256; ++i)
            D_001B6840[2][i] = -((i - 128) * 12827 / 32768);
        for (i = 0; i < 256; ++i)
            D_001B6840[3][i] = (i - 128) * 52291 / 32768;
        for (i = 0; i < 256; ++i)
            D_001B6840[0][i] = (i - 128) * 66120 / 32768;
        yuv_tables_ready = 1;
    }
}

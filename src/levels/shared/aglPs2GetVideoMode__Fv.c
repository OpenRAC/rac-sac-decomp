/* aglPs2GetVideoMode__Fv -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the video mode (512 lines at 50 Hz or 448 lines at 60 Hz) and the
 * default viewport and depth range, and logs once that the query is not
 * implemented.
 */

extern signed char D_FE_00226508;
extern const char D_FE_0012B0C8[];
extern const char D_FE_0012B0E8[];
extern const char D_FE_0012B130[];
extern const char D_FE_0012B150[];
extern void Printf__6ApeLogPCce(const char *format, ...);

typedef struct PlatformGlobals {
    char pad_000[0x330];
    int unk_330;                    /* 0x330 */
    int unk_334;                    /* 0x334 */
    int unk_338;                    /* 0x338 */
    int unk_33C;                    /* 0x33C */
    float nearZ;                    /* 0x340 */
    float farZ;                     /* 0x344 */
    int unk_348;                    /* 0x348 */
    int unk_34C;                    /* 0x34C */
    float centerX;                  /* 0x350 */
    float centerY;                  /* 0x354 */
    int offsetX;                    /* 0x358 */
    int offsetY;                    /* 0x35C */
    float width;                    /* 0x360 */
    float height;                   /* 0x364 */
    int left;                       /* 0x368 */
    int top;                        /* 0x36C */
    char pad_370[0xC8];
    unsigned long long flags;       /* 0x438 */
} PlatformGlobals;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;           /* 0x04 */
    unsigned short height;          /* 0x06 */
    unsigned short unk_08;          /* 0x08 */
    unsigned short unk_0A;          /* 0x0A */
    char pad_0C[8];
    float rate;                     /* 0x14 */
    unsigned short borderX;         /* 0x18 */
    unsigned short borderY;         /* 0x1A */
    unsigned short safeWidth;       /* 0x1C */
    unsigned short safeHeight;      /* 0x1E */
    char pad_20[1];
    unsigned char unk_21;           /* 0x21 */
} AglGlobals;

extern PlatformGlobals gplatformGlobals;
extern AglGlobals gaglGlobals;

#define PLATFORM_PAL (1LL << 34)

/* A twentieth of the picture on each side lies outside the safe area. */
static __inline__ int SafeBorder(int size)
{
    return size / 20;
}

void aglPs2GetVideoMode__Fv(void)
{
    PlatformGlobals *platform;
    AglGlobals *agl;

    if (!D_FE_00226508) {
        D_FE_00226508 = 1;
        Printf__6ApeLogPCce(D_FE_0012B0C8, D_FE_0012B0E8, 0x25E, D_FE_0012B130, D_FE_0012B150);
    }
    platform = &gplatformGlobals;
    agl = &gaglGlobals;
    agl->width = 512;
    agl->unk_08 = 0;
    agl->unk_0A = 0;
    agl->height = (platform->flags & PLATFORM_PAL) ? 512 : 448;
    agl->borderX = SafeBorder(agl->width);
    agl->borderY = SafeBorder(agl->height);
    agl->safeWidth = 462;
    agl->safeHeight = agl->height - agl->borderY * 2;
    agl->unk_21 = 1;
    agl->rate = (platform->flags & PLATFORM_PAL) ? 50.0f : 60.0f;
    platform->unk_330 = 0;
    platform->unk_334 = 0x20;
    platform->unk_338 = 0x3A;
    platform->unk_33C = 0x10;
    platform->nearZ = 1.0f;
    platform->farZ = 65525.0f;
    platform->unk_348 = 1;
    platform->unk_34C = 0xFFF5;
    platform->centerX = 2048.0f;
    platform->centerY = 2048.0f;
    platform->offsetX = 0x800;
    platform->offsetY = 0x800;
    platform->width = agl->width;
    platform->height = agl->height;
    platform->left = 0x7000;
    platform->top = (0x1000 - (int)platform->height) / 2 << 4;
}

/* SetApeGlobals__Fv -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the engine's start-up settings: the platform display flags are taken
 * from the launcher's shared state, then the graphics library receives its
 * buffer sizes and its frame, depth and texture layout.
 */

typedef struct { unsigned char c[4]; } APERGBA;

typedef union PlatformFlags {
    struct {
        unsigned long low : 32;
        unsigned char f32 : 1;
        unsigned char f33 : 1;
        unsigned char f34 : 1;
        unsigned char f35 : 1;
        unsigned char f36 : 1;
        unsigned char f37 : 1;
        unsigned char f38 : 1;
        unsigned char f39 : 1;
    } bits;
    unsigned long all;
} PlatformFlags;

typedef struct PlatformGlobals {
    char pad_000[0x434];
    int displayMode;                        /* 0x434 */
    PlatformFlags flags;                    /* 0x438 */
    unsigned int mcpSize;                   /* 0x440 */
    unsigned int mcpCode;                   /* 0x444 */
    unsigned int mcpData;                   /* 0x448 */
    unsigned int used;                      /* 0x44C */
    unsigned int free;                      /* 0x450 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;

typedef struct AglTarget {
    char pad_00[0x54];
    unsigned char clear;                    /* 0x54 */
    char pad_55[0x8B];
    struct AglView *view;                   /* 0xE0 */
    char pad_E4[0x14];
    unsigned char **hackFlag;               /* 0xF8 */
} AglTarget;

typedef struct AglView {
    char pad_00[0x10];
    APERGBA color;                          /* 0x10 */
} AglView;

typedef struct McpState {
    int w00;
    int command;                            /* 0x04 */
    char pad_08[0x30];
    PlatformFlags flags;                    /* 0x38 */
    char pad_40[0x1C094 - 0x40];
    AglTarget *mainTarget;                  /* 0x1C094 */
    AglTarget *hudTarget;                   /* 0x1C098 */
    void *level;                            /* 0x1C09C */
} McpState;

typedef struct McpStateRef { McpState *instance; } McpStateRef;
extern McpStateRef g_pMcpGlobals;
static __inline__ unsigned char Mcp_f32(McpState *mcp) { return mcp->flags.bits.f32; }
static __inline__ unsigned char Mcp_f33(McpState *mcp) { return mcp->flags.bits.f33; }
static __inline__ unsigned char Mcp_f34(McpState *mcp) { return mcp->flags.bits.f34; }
static __inline__ unsigned char Mcp_f37(McpState *mcp) { return mcp->flags.bits.f37; }

typedef struct AglGlobals {
    char pad_00[0x24];
    unsigned char enabled;                  /* 0x24 */
    char pad_25[0x2B];
    int heap[4];                            /* 0x50 */
    int w60;
    int w64;
    short h[32];                            /* 0x68 */
} AglGlobals;

extern AglGlobals gaglGlobals;

/* Graphics memory reserved for the effects of the level module. */
void SetApeGlobals__Fv(void)
{
    gplatformGlobals.displayMode = 2;
    gplatformGlobals.flags.bits.f32 = Mcp_f33(g_pMcpGlobals.instance);
    gplatformGlobals.flags.bits.f33 = Mcp_f32(g_pMcpGlobals.instance);
    gplatformGlobals.flags.bits.f34 = Mcp_f34(g_pMcpGlobals.instance);
    if (Mcp_f37(g_pMcpGlobals.instance)) {
        gplatformGlobals.flags.bits.f35 = 1;
        gplatformGlobals.flags.bits.f37 = 1;
    } else {
        gplatformGlobals.flags.bits.f35 = 0;
        gplatformGlobals.flags.bits.f37 = 0;
    }
    gaglGlobals.enabled = 1;
    gaglGlobals.heap[0] = 0;
    gaglGlobals.heap[1] = 0;
    gaglGlobals.heap[2] = 0;
    gaglGlobals.heap[3] = 0;
    gaglGlobals.w64 = 0;
    gaglGlobals.w60 = 0;
    gaglGlobals.h[0] = 0;
    gaglGlobals.h[1] = 640;
    gaglGlobals.h[2] = 0;
    gaglGlobals.h[3] = 460;
    gaglGlobals.h[4] = -1;
    gaglGlobals.h[5] = 0xA5A;
    gaglGlobals.h[6] = -1;
    gaglGlobals.h[7] = 2;
    gaglGlobals.h[8] = 0;
    gaglGlobals.h[9] = 0;
    gaglGlobals.h[10] = 2;
    gaglGlobals.h[11] = 448;
    gaglGlobals.h[12] = -1;
    gaglGlobals.h[13] = 2;
    gaglGlobals.h[14] = 0;
    gaglGlobals.h[15] = 0;
    gaglGlobals.h[16] = 0;
    gaglGlobals.h[17] = 1200;
    gaglGlobals.h[18] = 384;
    gaglGlobals.h[19] = 64;
    gaglGlobals.h[20] = 64;
    gaglGlobals.h[21] = 0;
    gaglGlobals.h[22] = 64;
    gaglGlobals.h[23] = 128;
    gaglGlobals.h[24] = 0;
    gaglGlobals.h[25] = 0;
    gaglGlobals.h[26] = 0;
    gaglGlobals.h[27] = 0;
    gaglGlobals.h[28] = 16;
    gaglGlobals.h[29] = 4;
    gaglGlobals.h[30] = 0;
    gaglGlobals.h[31] = 0x1000;
}

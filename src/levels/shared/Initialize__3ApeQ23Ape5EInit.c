/* Initialize__3ApeQ23Ape5EInit -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the engine systems selected by the flags (core, graphics, world),
 * then clears the debug flags and sets the default frame time. Returns false
 * as soon as one system fails.
 */

typedef unsigned int u32;

enum {
    APE_INIT_CORE = 1,
    APE_INIT_WORLD = 2,
    APE_INIT_AGL = 4
};

typedef struct Ape {
    int frame;                      /* 0x00 */
    char pad_04[8];
    float dt;                       /* 0x0C */
} Ape;

typedef struct DebugFlags {
    unsigned int bits;
} DebugFlags;

typedef struct ApeDebugFlags {
    DebugFlags *agl;                /* 0x00 */
    DebugFlags *world;              /* 0x04 */
} ApeDebugFlags;

extern const Ape *g_ape;
extern DebugFlags gaglDebugFlags;
extern DebugFlags gapeWorldDebugFlags;
extern ApeDebugFlags gapeDebugFlags;
extern float D_FE_00225364;

extern void *memset(void *dst, int value, u32 size);
extern Ape *Inst__3Ape(void);
extern int SystemInitialize__10ApeCoreMgr(void);
extern int Initialize__10ApeCoreMgr(void);
extern int Initialize__3Agl(void);
extern int Initialize__8ApeWorld(void);

int Initialize__3ApeQ23Ape5EInit(int flags)
{
    g_ape = Inst__3Ape();
    if (flags & APE_INIT_CORE) {
        if (!SystemInitialize__10ApeCoreMgr())
            return 0;
        if (!Initialize__10ApeCoreMgr())
            return 0;
    }
    if (flags & APE_INIT_AGL) {
        if (!Initialize__3Agl())
            return 0;
    }
    if (flags & APE_INIT_WORLD) {
        if (!Initialize__8ApeWorld())
            return 0;
    }
    memset(&gaglDebugFlags, 0, sizeof(gaglDebugFlags));
    memset(&gapeWorldDebugFlags, 0, sizeof(gapeWorldDebugFlags));
    memset(&gapeDebugFlags, 0, sizeof(gapeDebugFlags));
    gapeDebugFlags.agl = &gaglDebugFlags;
    gapeDebugFlags.world = &gapeWorldDebugFlags;
    Inst__3Ape()->dt = D_FE_00225364;
    return 1;
}

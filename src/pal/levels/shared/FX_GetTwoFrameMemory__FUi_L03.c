/* FX_GetTwoFrameMemory__FUi -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes memory that stays valid for two frames from the current frame's effect
 * buffer; returns null when it is full or the level has no such buffer.
 */

/* The end of the manager in the levels that carry the effect frame memory. */
typedef struct FxDrawObjManager {
    char pad_00[0x3BC1C];
    char *twoFrameStart[2];                 /* +0x00 */
    char *twoFrameEnd[2];                   /* +0x08 */
    char *twoFrameCur[2];                   /* +0x10 */
    char *oneFrameStart;                    /* +0x18 */
    char *oneFrameEnd;                      /* +0x1C */
    char *oneFrameCur;                      /* +0x20 */
    signed char frame;                      /* +0x24 */
} FxDrawObjManager;

typedef struct FxDrawObjManagerRef { FxDrawObjManager *instance; } FxDrawObjManagerRef;
extern FxDrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const char D_L03_002C1170[];
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern int GetFXFrameIndex__C14DrawObjManager(const FxDrawObjManager *self);
static __inline__ unsigned int TwoFrameRoom(const FxDrawObjManager *mgr) { return mgr->twoFrameEnd[mgr->frame] - mgr->twoFrameCur[mgr->frame]; }

void *FX_GetTwoFrameMemory__FUi(unsigned int size)
{
    FxDrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;
    char *memory;

    if (TwoFrameRoom(mgr) < size) {
        Printf__6ApeLogPCce(Make__9ApeStringPCce(D_L03_002C1170, size));
        return 0;
    }
    memory = mgr->twoFrameStart[GetFXFrameIndex__C14DrawObjManager(mgr)];
    _14DrawObjManager$s_singletonInstance.instance->twoFrameCur[_14DrawObjManager$s_singletonInstance.instance->frame] += size;
    return memory;
}

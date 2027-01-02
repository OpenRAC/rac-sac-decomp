/* FX_GetOneFrameMemory__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes memory that stays valid for one frame from the effect buffer; returns
 * null when it is full or the level has no such buffer.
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
extern const char D_L03_002C1120[];
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Printf__6ApeLogPCce(const char *format, ...);

void *FX_GetOneFrameMemory__FUi(unsigned int size)
{
    FxDrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;
    char *memory = mgr->oneFrameCur;

    if ((unsigned int)(mgr->oneFrameEnd - memory) < size) {
        Printf__6ApeLogPCce(Make__9ApeStringPCce(D_L03_002C1120, size));
        return 0;
    }
    mgr->oneFrameCur = memory + size;
    return memory;
}

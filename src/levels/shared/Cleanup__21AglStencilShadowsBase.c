/* Cleanup__21AglStencilShadowsBase -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the rendering shadow-caster count and invokes the current render
 * target's sub-object method, passing a pointer offset by its stored value.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_136130.c.
 */

extern short _21AglStencilShadowsBase$s_numOfRenderingShadowCasters;
extern struct AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;

struct AglRenderTarget {
    unsigned char pad_00[0xC];  /* 0x00 */
    struct AglRenderSub *sub;   /* 0x0C */
};

struct AglRenderSub {
    unsigned char pad_00[0x20];  /* 0x00 */
    short offset;                /* 0x20 */
    unsigned char pad_22[0x2];   /* 0x22 */
    void (*method)(char *);      /* 0x24 */
};

void Cleanup__21AglStencilShadowsBase(void)
{
    short *count = &_21AglStencilShadowsBase$s_numOfRenderingShadowCasters;
    struct AglRenderTarget *rt;
    struct AglRenderSub *sub;

    *count = 0;
    rt = _12AglRenderMgr$s_pRenderTarget;
    sub = rt->sub;
    sub->method((char *)rt + sub->offset);
}

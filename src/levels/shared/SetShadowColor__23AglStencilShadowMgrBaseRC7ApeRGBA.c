/* SetShadowColor__23AglStencilShadowMgrBaseRC7ApeRGBA -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the shadow colour of the main stencil shadow object.
 */

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

typedef struct AglStencilShadows {
    char pad_00[0x34];
    ApeRGBA color;                  /* 0x34 */
} AglStencilShadows;

extern AglStencilShadows _23AglStencilShadowMgrBase$s_mainStencilShadowObj;

static __inline__ void SetColor(AglStencilShadows *shadows, const ApeRGBA *color)
{
    shadows->color = *color;
}

void SetShadowColor__23AglStencilShadowMgrBaseRC7ApeRGBA(const ApeRGBA *color)
{
    SetColor(&_23AglStencilShadowMgrBase$s_mainStencilShadowObj, color);
}

/* HUD_Init__FP4VEC4 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the text limits of the front end and counts one more HUD start.
 */

typedef struct VEC4 VEC4;

extern unsigned char D_FE_00184FC0;
extern unsigned char D_FE_001A17C8;
extern void HUD_InitMaxCharDrop__Fv(void);

void HUD_Init__FP4VEC4(VEC4 *position)
{
    HUD_InitMaxCharDrop__Fv();
    D_FE_00184FC0++;
    D_FE_001A17C8++;
}

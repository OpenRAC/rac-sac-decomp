/* FADEOVERLAY_SetColor__FUiUcUc -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a color change for the shared fade overlay object.
 * Adapted from shared FADEOVERLAY_Refresh__FUiUcUcUcb (same overlay object
 * and call shape, different argument list).
 */

typedef struct tFADEOVERLAY tFADEOVERLAY;

extern char D_FE_00144C40[];

extern void FADEOVERLAYOBJ_SetColor__FP12tFADEOVERLAYUiUcUc(tFADEOVERLAY *overlay,
                                                              unsigned int id,
                                                              unsigned char red,
                                                              unsigned char green);

void FADEOVERLAY_SetColor__FUiUcUc(unsigned int id, unsigned char red,
                                   unsigned char green)
{
    FADEOVERLAYOBJ_SetColor__FP12tFADEOVERLAYUiUcUc((tFADEOVERLAY *)&D_FE_00144C40,
                                                    id, red, green);
}

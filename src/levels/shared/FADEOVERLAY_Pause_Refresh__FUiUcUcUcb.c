/* Refresh the pause overlay. */

typedef struct tFADEOVERLAY tFADEOVERLAY;

extern char D_FE_00144C60[];

extern void FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb(tFADEOVERLAY *overlay,
                                                                 unsigned int id,
                                                                 unsigned char red,
                                                                 unsigned char green,
                                                                 unsigned char blue,
                                                                 int flag);

void FADEOVERLAY_Pause_Refresh__FUiUcUcUcb(unsigned int id, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     int flag)
{
    FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb((tFADEOVERLAY *)&D_FE_00144C60,
                                                      id, red, green, blue,
                                                      flag);
}

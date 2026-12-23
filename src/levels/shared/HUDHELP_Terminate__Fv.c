/* HUDHELP_Terminate__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the help window to its hidden state.
 */

typedef struct HelpAnim {
    int time;       /* 0x00 */
    float scaleX;   /* 0x04 */
    float scaleY;   /* 0x08 */
    signed char id; /* 0x0C */
} HelpAnim;

extern HelpAnim D_L01_003A2F30;
extern int D_L01_0025CB7C;
extern int D_L01_0025CB84;
extern unsigned char D_L01_0025CB94;
extern unsigned char D_L01_0025CB95;
extern int D_L01_0025CB9C;
extern int D_L01_0025CBB4;
extern int D_L01_0025CBB8;

void HUDHELP_Terminate__Fv(void)
{
    D_L01_0025CB7C = 0;
    D_L01_0025CB84 = 0;
    D_L01_0025CB94 = 1;
    D_L01_0025CB95 = 0;
    D_L01_0025CB9C = 0;
    D_L01_003A2F30.time = 0;
    D_L01_003A2F30.scaleX = 1.0f;
    D_L01_003A2F30.scaleY = 0.1f;
    D_L01_003A2F30.id = -1;
    D_L01_0025CBB8 = 0;
    D_L01_0025CBB4 = 0;
}

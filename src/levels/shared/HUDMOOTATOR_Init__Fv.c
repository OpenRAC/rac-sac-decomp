/* HUDMOOTATOR_Init__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the caption and settings of the mootator notice and hides it.
 */

typedef struct HUDMOOTATOR_Data {
    int framesLeft;                 /* 0x00 */
    unsigned int opacity;           /* 0x04 */
    int unk_08;                     /* 0x08 */
    unsigned int unk_0C;            /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
    int captionId;                  /* 0x18 */
} HUDMOOTATOR_Data;

extern HUDMOOTATOR_Data HUDMOOTATOR_g_Data;

extern void HUDMOOTATOR_Terminate__Fv(void);

void HUDMOOTATOR_Init__Fv(void)
{
    HUDMOOTATOR_g_Data.unk_0C = 0x99999999;
    HUDMOOTATOR_g_Data.unk_10 = 0xFFFDF24D;
    HUDMOOTATOR_g_Data.unk_14 = 0;
    HUDMOOTATOR_g_Data.captionId = 0;
    HUDMOOTATOR_Terminate__Fv();
}

/* CAMDEBUG_PauseUpdate__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the debug camera pauses the update: its first flag has to be
 * set and its second one clear. The result is copied once through a one-byte boolean
 * before it is returned; the retail code makes this redundant copy too.
 */

/* A boolean kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern unsigned char D_L01_0024D1F5;
extern unsigned char D_L01_0024D1F4;

int CAMDEBUG_PauseUpdate__Fv(void)
{
    Bool8 pause;

    pause.value = D_L01_0024D1F5 && !D_L01_0024D1F4;
    return pause.value;
}

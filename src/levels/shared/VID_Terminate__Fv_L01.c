/* VID_Terminate__Fv -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the current movie: closes it, lets the sound run again, returns to the normal
 * game mode and calls the completion callback. A skippable movie is also
 * recorded as seen in the two flag tables of its level.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct AglMovie {
    char pad_000[0x104];
    int status;                             /* 0x104 */
} AglMovie;

typedef struct MovieDone {
    void (*value)(void *);
} MovieDone;

typedef struct MovieDoneData {
    void *value;
} MovieDoneData;

extern int D_L01_0025321C;
extern AglMovie *D_L01_00253220;
extern MovieDone D_L01_00253224;
extern MovieDoneData D_L01_00253228;
extern int D_L01_00253230;
extern int D_L01_00253234;
extern unsigned char D_L01_00253238;
extern int gCurrentVideoId;
extern int gCurrentVideoLevel;
extern void Close__8AglMovie(AglMovie *movie);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int argument);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int offset, unsigned short value, unsigned char bit);

static __inline__ int IsClosed(AglMovie *movie)
{
    return movie->status == 2;
}

void VID_Terminate__Fv(void)
{
    if (D_L01_0025321C) {
        int bit;

        if (D_L01_00253220 != 0) {
            if (!IsClosed(D_L01_00253220)) {
                Close__8AglMovie(D_L01_00253220);
            }
            D_L01_00253220 = 0;
            SOUND_PauseAll__Fb(0);
            SOUND_Update__FPC7MATRIX4T0(0, 0);
            gCurrentVideoId = -1;
            gCurrentVideoLevel = -1;
        }
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        if (D_L01_00253224.value != 0) {
            D_L01_00253224.value(D_L01_00253228.value);
            D_L01_00253224.value = 0;
            D_L01_00253228.value = 0;
        }
        bit = D_L01_00253230;
        if (bit >= 0 && D_L01_00253238) {
            unsigned int offset = (D_L01_00253234 - 1) * 2;

            GLOBAL_SetFlagBitU16__FUiUsUc(offset, 1, bit);
            GLOBAL_SetFlagBitU16__FUiUsUc(offset + 0x7E, 1, bit);
        }
    }
}

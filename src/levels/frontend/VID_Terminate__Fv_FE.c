/* VID_Terminate__Fv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the current movie: closes it, lets the sound run again, returns to the normal
 * game mode and calls the completion callback.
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

extern int D_FE_000F0120;
extern AglMovie *D_FE_000F0124;
extern MovieDone D_FE_000F0128;
extern MovieDoneData D_FE_000F012C;
extern int gCurrentVideoId;
extern int gCurrentVideoLevel;
extern void Close__8AglMovie(AglMovie *movie);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int argument);

static __inline__ int IsClosed(AglMovie *movie)
{
    return movie->status == 2;
}

void VID_Terminate__Fv(void)
{
    if (D_FE_000F0120) {
        if (D_FE_000F0124 != 0) {
            if (!IsClosed(D_FE_000F0124)) {
                Close__8AglMovie(D_FE_000F0124);
            }
            D_FE_000F0124 = 0;
            SOUND_PauseAll__Fb(0);
            SOUND_Update__FPC7MATRIX4T0(0, 0);
            gCurrentVideoId = -1;
            gCurrentVideoLevel = -1;
        }
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        if (D_FE_000F0128.value != 0) {
            D_FE_000F0128.value(D_FE_000F012C.value);
            D_FE_000F0128.value = 0;
            D_FE_000F012C.value = 0;
        }
    }
}

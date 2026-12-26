/* VID_LevelStartup_MovieRender__FPb -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the level's opening movie, and closes it once it has ended or the player
 * skips it.
 */

typedef struct AglMovie {
    char pad_000[0x104];
    int finished;                           /* 0x104 */
} AglMovie;

typedef struct ApeInputDevice {
    char pad_00[0xC];
    unsigned int pressed;                   /* 0x0C */
} ApeInputDevice;

extern int D_FE_000F0120;                   /* movie is open */
extern AglMovie *D_FE_000F0124;
extern unsigned char D_FE_000F0488;         /* movie can be skipped */
extern ApeInputDevice *CONTROLLER_GetApeInputDevice__Fv(void);
extern void LEVELSTARTUP_SetMovieSkipped__Fb(int skipped);
extern void Play__8AglMovie(AglMovie *self);
extern void Close__8AglMovie(AglMovie *self);

void VID_LevelStartup_MovieRender__FPb(unsigned char *playing)
{
    if (D_FE_000F0120 != 0 && D_FE_000F0124 != 0) {
        int skipped = 0;

        if (D_FE_000F0488 && (CONTROLLER_GetApeInputDevice__Fv()->pressed & 0x4000)) {
            skipped = 1;
            LEVELSTARTUP_SetMovieSkipped__Fb(1);
        }
        if (!skipped && !D_FE_000F0124->finished) {
            Play__8AglMovie(D_FE_000F0124);
        } else {
            Close__8AglMovie(D_FE_000F0124);
            D_FE_000F0124 = 0;
            *playing = 0;
        }
    }
}

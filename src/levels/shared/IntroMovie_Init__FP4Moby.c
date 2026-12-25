/* IntroMovie_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the introduction movie object only when its movie has not been seen in this world yet
 * and the level was entered from the place the object asks for, if it asks for one.
 */

typedef struct IntroMovieParams {
    int entry;                                  /* 0x00 */
} IntroMovieParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char movie;                        /* 0x45 */
    unsigned char phase;                        /* 0x46 */
    char pad_47[0xD];
    IntroMovieParams *params;                   /* 0x54 */
} Moby;

typedef struct GlobalVars {
    char pad_0000[0xEC4];
    int entry;                                  /* 0xEC4 */
} GlobalVars;

extern int G_levelId;
extern GlobalVars *pGV;
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ int GetWorld(int level)
{
    return level != 0 ? (level - 1) / 3 + 1 : 0;
}

static __inline__ int IsMovieSeen(int level, unsigned char movie)
{
    return GLOBAL_GetFlagBitU16__FUiUc((GetWorld(level) - 1) * 2, movie);
}

int IntroMovie_Init__FP4Moby(Moby *self)
{
    int entry;

    self->phase = 0;
    if (IsMovieSeen(G_levelId, self->movie))
        return -1;
    entry = self->params->entry;
    if (entry == 0 || pGV->entry == entry)
        return 1;
    return -1;
}

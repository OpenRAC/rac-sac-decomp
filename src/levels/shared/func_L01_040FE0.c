/* func_L01_040FE0 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests the movie that belongs to the current level and marks the moby as waiting
 * for it. The retail code itself sets the movie to 0 again for level 4, although it
 * already starts at 0.
 */

typedef struct GlobalVars {
    char pad_000[0xED8];
    int movieLevel; /* 0xED8 */
} GlobalVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
} Moby;

typedef void (*MovieCompletion)(void *context);

extern GlobalVars *pGV;
extern void func_L01_040FB0(void *context);
extern void VID_MovieRequest__FUiUibPFPv_vPviT2(unsigned int group, unsigned int movie, unsigned char loop,
                                                MovieCompletion completion, void *context, int arg,
                                                unsigned char flag);

void func_L01_040FE0(Moby *self)
{
    unsigned int movie = 0;

    switch (pGV->movieLevel) {
    case 2:
        movie = 1;
        break;
    case 4:
        movie = 0;
        break;
    case 5:
        movie = 7;
        break;
    case 7:
        movie = 3;
        break;
    case 8:
        movie = 4;
        break;
    case 9:
        movie = 2;
        break;
    case 10:
        movie = 5;
        break;
    }
    VID_MovieRequest__FUiUibPFPv_vPviT2(36, movie, 0, func_L01_040FB0, self, -1, 0);
    self->mode = 2;
}

/* DanceRoseEvent_Completed__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the dance event: plays the chapter movie when its flag is not set yet,
 * otherwise goes on as if the movie had finished.
 */

struct Moby;
struct AglMovie;

extern int G_levelId;
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void DanceRoseEvent_MovieFinishedCB__FPv(void *data);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int a, void (*finished)(void *), void *data, int b, int c);

static __inline__ int GetChapter(void)
{
    if (G_levelId != 0) {
        return (G_levelId - 1) / 3 + 1;
    }
    return 0;
}

void DanceRoseEvent_Completed__FP4Moby(struct Moby *self)
{
    if (!GLOBAL_GetFlagBitU16__FUiUc((GetChapter() - 1) * 2, 1)) {
        VID_MovieRequest__FUibPFPv_vPviT1(1, 1, DanceRoseEvent_MovieFinishedCB__FPv, 0, 0, 1);
    } else {
        DanceRoseEvent_MovieFinishedCB__FPv(0);
    }
}

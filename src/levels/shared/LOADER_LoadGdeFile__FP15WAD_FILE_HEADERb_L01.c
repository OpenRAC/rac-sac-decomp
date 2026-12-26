/* LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stands in for the loader of model files in the level modules: it loads nothing and returns the
 * handle that means "no model" for every file, for a missing one as an unsigned constant and
 * otherwise from a variable that holds -1.
 *
 * Without effect: a file whose state is negative returns by a branch of its own, with the same
 * handle as the end of the function, so the compiler joins the two and drops the read of the state.
 * It only shows in the test of the file, which stays a branch with two returns instead of becoming
 * a conditional move between the two constants. The full loader of the sibling game tests the state
 * at the same point.
 */

typedef struct WAD_FILE_HEADER {
    char pad_00[0x78];
    int state;                      /* 0x78 */
} WAD_FILE_HEADER;

unsigned int LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(WAD_FILE_HEADER *file, int option)
{
    int handle = -1;

    if (file == 0)
        return 0xFFFFFFFF;
    if (file->state < 0)
        return handle;
    return handle;
}

/* VID_SimplePlayMovie__FPCcPbbi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a movie when the movie subsystem is enabled and records the result.
 * On success the movie's two float fields are set to 1.0 and the caller's
 * flag is set, and the loop flag is stored only on that path.
 */

extern char D_FE_000F0120[];
extern char D_FE_000F0124[];
extern char D_FE_000F0488[];
extern char *Open__8AglMoviePCcUi(const char *name, unsigned int arg);

void VID_SimplePlayMovie__FPCcPbbi(const char *name, unsigned char *done, int loop, unsigned int arg)
{
    char *movie;

    if (*(unsigned int *)D_FE_000F0120 != 0) {
        movie = Open__8AglMoviePCcUi(name, arg);
        *(char **)D_FE_000F0124 = movie;
        if (movie != 0) {
            *(float *)(movie + 0x108) = 1.0f;
            *(float *)(movie + 0x10C) = 1.0f;
            *done = 1;
            D_FE_000F0488[0] = loop;
        }
    }
}

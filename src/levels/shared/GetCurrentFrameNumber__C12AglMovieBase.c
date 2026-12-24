/* GetCurrentFrameNumber__C12AglMovieBase -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of the frame being shown, or 0 when no movie is open.
 */

typedef struct MovieHandle {
    char pad_00[0xC];
    int frameNumber;                        /* 0x0C */
} MovieHandle;

typedef struct AglMovieBase {
    char name[0x100];                       /* 0x000 */
    MovieHandle *handle;                    /* 0x100 */
} AglMovieBase;

int GetCurrentFrameNumber__C12AglMovieBase(const AglMovieBase *self)
{
    if (self->handle == 0) {
        return 0;
    }
    return self->handle->frameNumber;
}

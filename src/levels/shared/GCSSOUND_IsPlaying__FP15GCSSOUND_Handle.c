/* GCSSOUND_IsPlaying__FP15GCSSOUND_Handle -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the sound of a handle exists and has not finished.
 */

typedef struct {
    char pad_00[8];
    unsigned int sound;     /* 0x08 */
    int source;             /* 0x0C, index of the source configuration */
} GCSSOUND_Handle;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsDone__FUi(unsigned int handle);

unsigned char GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(const GCSSOUND_Handle *handle)
{
    if (!SOUND_IsHandleValid__FUi(handle->sound)) {
        return 0;
    }
    return SOUND_IsDone__FUi(handle->sound) ^ 1;
}

/* GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a sound source, first stopping the sound its handle still holds.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[8];
    unsigned int sound;     /* 0x08 */
    int source;             /* 0x0C, index of the source configuration */
} GCSSOUND_Handle;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handle(int source, const VEC3 *pos, GCSSOUND_Handle *handle);

void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *handle, unsigned char loop, unsigned char force)
{
    if (handle != 0 && SOUND_IsHandleValid__FUi(handle->sound)) {
        GCSSOUND_Stop__FP15GCSSOUND_Handle(handle);
    }
    GCSSOUND_PlayInternal__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_Handle(source, pos, handle);
}

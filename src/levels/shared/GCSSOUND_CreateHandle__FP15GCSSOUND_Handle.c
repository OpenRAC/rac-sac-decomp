/* GCSSOUND_CreateHandle__FP15GCSSOUND_Handle -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int G_invalidSoundHandle;

typedef struct GCSSOUND_Handle {
    char pad[8];
    int sound;
} GCSSOUND_Handle;

void GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle)
{
    handle->sound = G_invalidSoundHandle;
}

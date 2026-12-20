/* LevelMusic_FadeOutCurrent__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades out the music stream held in one slot of the level music table,
 * then clears the slot.
 */

extern char *D_L01_0026C190[];
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(void *inst, float from, float to);

void LevelMusic_FadeOutCurrent__FUi(unsigned int idx)
{
    char **slot = &D_L01_0026C190[idx];
    unsigned int *handle;
    unsigned int inst;

    if (*slot != 0) {
        handle = *(unsigned int **)(*slot + 0x58);
        inst = handle[0];
        if (inst != 0) {
            SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff((void *)inst, 5.0f, 0.0f);
            handle[0] = 0;
        }
        *slot = 0;
    }
}

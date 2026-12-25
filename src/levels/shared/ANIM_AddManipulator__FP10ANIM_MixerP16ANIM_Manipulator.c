/* ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a manipulator to the mixer's list when one of its ten slots is free.
 */

typedef struct ANIM_Instance ANIM_Instance;

typedef struct ANIM_Mixer {
    int unk_00;                 /* 0x00 */
    ANIM_Instance *current;     /* 0x04 */
    ANIM_Instance *previous;    /* 0x08 */
    int unk_0C;                 /* 0x0C */
    float unk_10;               /* 0x10 */
    unsigned char unk_14;       /* 0x14 */
    unsigned char unk_15;       /* 0x15 */
    unsigned char manipulatorCount; /* 0x16 */
    unsigned char unk_17;       /* 0x17 */
    short unk_18;               /* 0x18 */
    int unk_1C;                 /* 0x1C */
    struct ANIM_Manipulator *manipulators[10]; /* 0x20 */
} ANIM_Mixer;

void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer,
    struct ANIM_Manipulator *manipulator)
{
    if (mixer->manipulatorCount + 1 <= 10) {
        mixer->manipulators[mixer->manipulatorCount] = manipulator;
        mixer->manipulatorCount++;
    }
}

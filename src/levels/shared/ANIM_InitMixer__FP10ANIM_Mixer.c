/* ANIM_InitMixer__FP10ANIM_Mixer -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets an animation mixer: no instances, no manipulators and the
 * float at 0x10 set to 1.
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

void ANIM_InitMixer__FP10ANIM_Mixer(ANIM_Mixer *mixer)
{
    unsigned int i;

    mixer->unk_17 = 0;
    mixer->unk_10 = 1.0f;
    mixer->unk_18 = 0;
    mixer->unk_14 = 0;
    mixer->manipulatorCount = 0;
    mixer->unk_15 = 0;
    mixer->previous = 0;
    mixer->unk_0C = 0;
    mixer->current = 0;
    mixer->unk_1C = 0;
    for (i = 0; i < 10; i++)
        mixer->manipulators[i] = 0;
}

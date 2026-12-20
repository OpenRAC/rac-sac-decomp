/* GiantQwarkChargePad_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the two looping sounds of the charge pad: each handle that is
 * still valid is stopped and reset to the invalid handle value.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaLaserQwark_Term__FP4Moby.c.
 */

struct Moby;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int G_invalidSoundHandle;

struct ChargePad_58 {
    unsigned char pad_00[8];
    int sound_handle_08;   /* 0x08 */
    int sound_handle_0C;   /* 0x0C */
};

struct ChargePad {
    unsigned char pad_00[0x58];
    struct ChargePad_58 *field_58;
};

void GiantQwarkChargePad_Term__FP4Moby(struct Moby *self)
{
    struct ChargePad_58 *s;

    s = ((struct ChargePad *)self)->field_58;
    if (SOUND_IsHandleValid__FUi(s->sound_handle_08) != 0) {
        SOUND_StopPositionalSound__FUib(s->sound_handle_08, 1);
        s->sound_handle_08 = G_invalidSoundHandle;
    }
    if (SOUND_IsHandleValid__FUi(s->sound_handle_0C) != 0) {
        SOUND_StopPositionalSound__FUib(s->sound_handle_0C, 1);
        s->sound_handle_0C = G_invalidSoundHandle;
    }
}

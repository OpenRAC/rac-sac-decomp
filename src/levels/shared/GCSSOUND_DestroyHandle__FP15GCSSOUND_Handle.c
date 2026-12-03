/* Reset the sound handle's field to the default value. */

struct SoundHandle {
    unsigned char prefix[8];
    unsigned int value;
};

extern unsigned int D_L24_20B190;

void GCSSOUND_DestroyHandle__FP15GCSSOUND_Handle(struct SoundHandle *handle)
{
    handle->value = D_L24_20B190;
}

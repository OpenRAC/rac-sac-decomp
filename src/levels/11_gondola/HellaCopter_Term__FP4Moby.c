struct SoundEmitter {
    unsigned char reserved[0x30];
    unsigned int handle;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct SoundEmitter *sound;
};

extern void MOBY_StopSound__FUi(unsigned int handle);

void HellaCopter_Term__FP4Moby(struct Moby *moby)
{
    unsigned int handle = moby->sound->handle;
    if (handle != 0)
        MOBY_StopSound__FUi(handle);
}

/* Clear the active state and set the initialization flags. */

struct Moby {
    unsigned char prefix[0x64];
    unsigned int flags;
};

extern void MOBY_SetActive__FP4Mobyb(struct Moby *object, int active);

unsigned int GCS_WaveCorvetteGrid_Init__FP4Moby(struct Moby *object)
{
    MOBY_SetActive__FP4Mobyb(object, 0);
    object->flags |= 0x830;
    return 1;
}

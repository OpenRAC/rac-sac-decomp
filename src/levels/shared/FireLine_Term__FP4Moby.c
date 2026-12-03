/* Stop the sound identified by the object's runtime storage. */

struct SoundRecord {
    unsigned char prefix[0x54];
    unsigned int handle;
};

struct Moby {
    unsigned char prefix[0x58];
    struct SoundRecord *runtimeData;
};

extern void MOBY_StopSound__FUi(unsigned int handle);

void FireLine_Term__FP4Moby(struct Moby *object)
{
    MOBY_StopSound__FUi(object->runtimeData->handle);
}

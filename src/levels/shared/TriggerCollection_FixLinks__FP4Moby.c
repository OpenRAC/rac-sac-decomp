struct TriggerLink;

struct Moby {
    unsigned char reserved[0x45];
    unsigned char count;
    unsigned char reserved_46[0xE];
    struct TriggerLink *links;
};

extern int GU_SetupTriggerLinkArray__FP11TriggerLinkUi(struct TriggerLink *links, unsigned int count);

void TriggerCollection_FixLinks__FP4Moby(struct Moby *object)
{
    object->count = GU_SetupTriggerLinkArray__FP11TriggerLinkUi(object->links, 16);
}

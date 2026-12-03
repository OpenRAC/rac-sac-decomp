struct MobyLink;

struct Moby {
    unsigned char reserved[0x45];
    unsigned char count;
    unsigned char reserved_46[0xE];
    struct MobyLink *links;
};

extern int GU_SetupMobyLinkArray__FP8MobyLinkUi(struct MobyLink *links, unsigned int count);

void MobyCollection_FixLinks__FP4Moby(struct Moby *object)
{
    object->count = GU_SetupMobyLinkArray__FP8MobyLinkUi(object->links, 16);
}

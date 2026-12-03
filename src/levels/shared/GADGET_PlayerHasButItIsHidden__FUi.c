struct GadgetData {
    unsigned char reserved[0x70];
    int ownership;
};

extern struct GadgetData *GADGET_GetData__FUi(unsigned int gadget);

int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget)
{
    const struct GadgetData *data = GADGET_GetData__FUi(gadget);
    return data->ownership == 2;
}

struct GadgetData {
    unsigned char reserved[0x4];
    int type;
};

extern struct GadgetData *GADGET_GetData__FUi(unsigned int gadget);

int GADGET_IsGadgetOfType__F7eGADGET12eGADGET_TYPE(unsigned int gadget, int type)
{
    const struct GadgetData *data = GADGET_GetData__FUi(gadget);
    if (data != 0)
        return data->type == type;
    return 0;
}

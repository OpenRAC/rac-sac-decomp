struct GadgetData {
    unsigned char reserved[0x5C];
    unsigned int power_level;
};

extern struct GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void GADGET_FillAmmo__FUi(unsigned int gadget);

int GADGET_SetPowerLevel__FUiUib(unsigned int gadget, unsigned int level, int refill)
{
    if (gadget < 0x28) {
        if (level < 8) {
            GADGET_GetData__FUi(gadget)->power_level = level;
            if (refill)
                GADGET_FillAmmo__FUi(gadget);
            return 1;
        }
    }
    return 0;
}

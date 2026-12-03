struct GadgetLevel;

extern struct GadgetLevel *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);

int GADGET_GadgetHasLevel__FUiUi(unsigned int gadget, unsigned int level)
{
    return GADGET_GetDefAtLevel__FUiUi(gadget, level) != 0;
}

struct MobyType;
extern struct MobyType *D_L04_289A18;
extern void GadgetBot_ResetStackData__Fv(void);

void GadgetBot_ResetType__FP8MobyType(struct MobyType *type)
{
    D_L04_289A18 = 0;
    GadgetBot_ResetStackData__Fv();
}

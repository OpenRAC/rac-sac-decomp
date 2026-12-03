struct MobyType;
extern struct MobyType *D_L23_20C80C;
extern void PirateShared_Init__Fv(void);

void PirateMelee_InitType__FP8MobyType(struct MobyType *type)
{
    D_L23_20C80C = type;
    PirateShared_Init__Fv();
}

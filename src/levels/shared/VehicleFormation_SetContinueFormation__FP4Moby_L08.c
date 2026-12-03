struct Moby;
extern struct Moby *D_L08_1F06C4;
extern int D_L08_1F06D0;
extern int D_L08_1F06D4;

void VehicleFormation_SetContinueFormation__FP4Moby(struct Moby *formation)
{
    D_L08_1F06C4 = formation;
    D_L08_1F06D4 = D_L08_1F06D0;
}

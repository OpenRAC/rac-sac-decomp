struct MobyType;
extern struct MobyType *D_L01_26C4D4;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int effect);

void Lvl01TankShot_InitType__FP8MobyType(struct MobyType *type)
{
    D_L01_26C4D4 = type;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x16);
}

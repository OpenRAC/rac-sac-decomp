/* HenchbotCarnival_GetExtraContentSize__Fv -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the largest transient data among the states of the henchbot, adds the extra
 * size of the state machine and keeps the total, rounded up to 4 bytes.
 */

extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L10_0026DAB0;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int HenchbotCarnival_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    AddState(&size, 0x0);
    AddState(&size, 0x0);
    AddState(&size, 0x10);
    AddState(&size, 0x4);
    AddState(&size, 0x20);
    AddState(&size, 0xC);
    AddState(&size, 0x30);
    AddState(&size, 0x30);
    AddState(&size, 0x30);
    AddState(&size, 0x0);
    AddState(&size, 0x4);
    AddState(&size, 0x0);
    AddState(&size, GetTransientDataSize__14TangleVineTrap());
    AddState(&size, 0xC);
    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L10_0026DAB0 = total;
    return total;
}

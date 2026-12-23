/* NightWatchmanMobile_GetExtraContentSize__Fv -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the largest transient data size among the states of this enemy, adds what the
 * state machine itself needs, and stores and returns the total rounded up to 4 bytes.
 */

extern int GetTransientDataSize__10BasicChase(void);
extern int GetTransientDataSize__8BackAway(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern float D_L01_003B259C;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Makes room for the transient data of one more state. */
static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int NightWatchmanMobile_GetExtraContentSize__Fv(void)
{
    int size = 0;

    AddState(&size, 0x78);
    AddState(&size, 0x0);
    AddState(&size, 0x14);
    AddState(&size, 0x1);
    AddState(&size, 0x4);
    AddState(&size, 0x0);
    AddState(&size, 0x0);
    AddState(&size, 0x4);
    AddState(&size, 0x0);
    AddState(&size, GetTransientDataSize__10BasicChase());
    AddState(&size, GetTransientDataSize__8BackAway());
    AddState(&size, 0x0);
    AddState(&size, 0x1);
    AddState(&size, 0x0);
    AddState(&size, 0x14);
    AddState(&size, GetTransientDataSize__14TangleVineTrap());
    AddState(&size, 0xC);
    D_L01_003B259C = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    return D_L01_003B259C;
}

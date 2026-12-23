/* Amoeboid_GetExtraContentSize__Fv -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the extra memory an amoeboid needs: the largest transient data of its
 * states plus that of the state machine, rounded up to four bytes.
 */

extern int D_L16_00275C04;
extern int GetTransientDataSize__10BasicChase(void);
extern int GetTransientDataSize__8BackAway(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Makes room for the transient data of one more state. */
static __inline__ void AddState(int *size, int n)
{
    *size = *Max(size, &n);
}

int Amoeboid_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int extra;
    int total;

    AddState(&size, 0x18);
    AddState(&size, 0x18);
    AddState(&size, 0);
    AddState(&size, 0x1C);
    AddState(&size, 0x14);
    AddState(&size, 8);
    AddState(&size, GetTransientDataSize__10BasicChase());
    AddState(&size, GetTransientDataSize__8BackAway());
    AddState(&size, 8);
    AddState(&size, 0x30);
    AddState(&size, 0x30);
    AddState(&size, 0x30);
    AddState(&size, GetTransientDataSize__14TangleVineTrap());
    AddState(&size, 0xC);
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (size + extra + 3) & ~3;
    D_L16_00275C04 = total;
    return total;
}

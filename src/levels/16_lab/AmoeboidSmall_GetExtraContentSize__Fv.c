/* AmoeboidSmall_GetExtraContentSize__Fv -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the extra memory a small amoeboid needs: the largest transient data of its
 * states plus that of the state machine, rounded up to 4 bytes and kept in a global.
 */

extern int GetTransientDataSize__10BasicChase(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L16_00275C64;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Raises the size to that of one more state. */
static __inline__ void IncludeState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int AmoeboidSmall_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    IncludeState(&size, 24);
    IncludeState(&size, 20);
    IncludeState(&size, GetTransientDataSize__10BasicChase());
    IncludeState(&size, 8);
    IncludeState(&size, 0);
    IncludeState(&size, 8);
    IncludeState(&size, 20);
    IncludeState(&size, 8);
    IncludeState(&size, 48);
    IncludeState(&size, 48);
    IncludeState(&size, 48);
    IncludeState(&size, GetTransientDataSize__14TangleVineTrap());
    IncludeState(&size, 12);
    IncludeState(&size, 0);
    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L16_00275C64 = total;
    return total;
}

/* CasinoGuard_GetExtraContentSize__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how many extra bytes a casino guard needs: the largest of the data
 * sizes of his states plus the state machine's own extra, rounded up to 4
 * bytes. The result is recorded in a module word and returned. The game also takes
 * in the states of size zero and the sizes it has already covered, which cannot
 * change the result.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern unsigned int GetTransientDataSize__14TangleVineTrap(void);
extern int D_L13_0025E32C;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int CasinoGuard_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    Reserve(&size, 1);
    Reserve(&size, 0x14);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0x78);
    Reserve(&size, GetTransientDataSize__14TangleVineTrap());
    Reserve(&size, 4);
    Reserve(&size, 1);
    Reserve(&size, 1);

    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L13_0025E32C = total;
    return total;
}

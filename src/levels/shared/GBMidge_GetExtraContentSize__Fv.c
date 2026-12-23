/* GBMidge_GetExtraContentSize__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size of the midge's extra content: its largest state plus the
 * state machine's transient data, rounded up to four bytes.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern unsigned int D_L20_00206AF0;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Widens the size to hold a state of n bytes. */
static __inline__ void AddState(int *size, int n)
{
    *size = *Max(size, &n);
}

int GBMidge_GetExtraContentSize__Fv(void)
{
    int size;

    size = 0;
    AddState(&size, 4);
    AddState(&size, 4);
    AddState(&size, 20);
    AddState(&size, 4);
    AddState(&size, 200);
    AddState(&size, 0);
    D_L20_00206AF0 = (size + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;
    return D_L20_00206AF0;
}

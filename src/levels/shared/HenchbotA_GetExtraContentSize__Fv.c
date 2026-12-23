/* HenchbotA_GetExtraContentSize__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The states of HenchbotA each need some transient data. Takes the largest
 * of their sizes, adds what the state machine itself needs, rounds up to 4
 * bytes, records the result in a module word and returns it.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L04_00289DB0;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int HenchbotA_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    Reserve(&size, 4);
    Reserve(&size, 0x10);
    Reserve(&size, 0xC);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0x10);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0x10);

    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L04_00289DB0 = total;
    return total;
}

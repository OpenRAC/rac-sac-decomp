/* RobotNinja_GetExtraContentSize__Fv -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The states of RobotNinja each need some transient data. Takes the largest
 * of their sizes, adds what the state machine itself needs, rounds up to 4
 * bytes, records the result in a module word and returns it.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int D_L04_0028AB88;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int RobotNinja_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    Reserve(&size, 0);
    Reserve(&size, 0x10);
    Reserve(&size, 0x14);
    Reserve(&size, 0x24);
    Reserve(&size, 0x14);
    Reserve(&size, 0);
    Reserve(&size, 8);
    Reserve(&size, 0x30);
    Reserve(&size, 1);
    Reserve(&size, 1);
    Reserve(&size, 0x34);
    Reserve(&size, 4);
    Reserve(&size, 4);
    Reserve(&size, 1);
    Reserve(&size, 4);
    Reserve(&size, 4);
    Reserve(&size, GetTransientDataSize__14TangleVineTrap());
    Reserve(&size, 4);
    Reserve(&size, 0x78);
    Reserve(&size, 0);
    Reserve(&size, 0xC);
    Reserve(&size, 0);

    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L04_0028AB88 = total;
    return total;
}

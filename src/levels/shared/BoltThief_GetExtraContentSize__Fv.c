/* BoltThief_GetExtraContentSize__Fv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The states of BoltThief each need some transient data. Takes the
 * largest of their sizes, adds what the state machine itself needs, rounds
 * up to 4 bytes, records the result in a module word and returns it.
 *
 * Adapted from rac-sac-decomp src/levels/21_shower/Arena4Camera_GetExtraContentSize__Fv.c.
 */

extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L16_00275DC4;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int BoltThief_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    Reserve(&size, 0x18);
    Reserve(&size, 0x18);
    Reserve(&size, 0x18);
    Reserve(&size, 0x18);
    Reserve(&size, 0x38);
    Reserve(&size, 0x18);
    Reserve(&size, 0x18);
    Reserve(&size, 1);
    Reserve(&size, 4);
    Reserve(&size, 0x1C);
    Reserve(&size, 0x38);
    Reserve(&size, 0xC);
    Reserve(&size, 0x14);
    Reserve(&size, 0xC);
    Reserve(&size, 0x78);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0x20);
    Reserve(&size, 8);
    Reserve(&size, GetTransientDataSize__14TangleVineTrap());

    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L16_00275DC4 = total;
    return total;
}

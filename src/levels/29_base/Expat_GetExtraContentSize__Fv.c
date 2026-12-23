/* Expat_GetExtraContentSize__Fv -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The states of the expat each need some transient data. Takes the largest of
 * their sizes, adds what the state machine itself needs, rounds up to 4 bytes,
 * records the result in a module word and returns it.
 */

extern int GetTransientDataSize__10BasicChase(void);
extern int GetTransientDataSize__8BackAway(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L29_0027E140;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int Expat_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    Reserve(&size, 0);
    Reserve(&size, 1);
    Reserve(&size, GetTransientDataSize__10BasicChase());
    Reserve(&size, 0x14);
    Reserve(&size, GetTransientDataSize__8BackAway());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0x78);
    Reserve(&size, GetTransientDataSize__14TangleVineTrap());
    Reserve(&size, 0);
    Reserve(&size, 0xC);
    Reserve(&size, 0);

    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L29_0027E140 = total;
    return total;
}

/* ExpatGondola_GetExtraContentSize__Fv -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the largest transient data size among the states of the enemy, adds what the
 * state machine itself needs and stores and returns the total rounded up to 4 bytes.
 */

extern int GetTransientDataSize__8BackAway(void);
extern int GetTransientDataSize__10BasicChase(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);

extern int D_L11_00284288;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Raises the running maximum to the size of one more state. */
static __inline__ void RaiseTo(int *largest, int size)
{
    *largest = *Max(largest, &size);
}

int ExpatGondola_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    RaiseTo(&size, 0x0);
    RaiseTo(&size, 0x4);
    RaiseTo(&size, 0x4);
    RaiseTo(&size, 0x20);
    RaiseTo(&size, 0x0);
    RaiseTo(&size, 0x1C);
    RaiseTo(&size, 0x28);
    RaiseTo(&size, 0xC);
    RaiseTo(&size, 0x30);
    RaiseTo(&size, 0x30);
    RaiseTo(&size, 0x0);
    RaiseTo(&size, 0x4);
    RaiseTo(&size, 0x0);
    RaiseTo(&size, GetTransientDataSize__8BackAway());
    RaiseTo(&size, GetTransientDataSize__10BasicChase());
    RaiseTo(&size, GetTransientDataSize__14TangleVineTrap());
    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L11_00284288 = total;
    return total;
}

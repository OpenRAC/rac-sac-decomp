/* SensorDog_GetExtraContentSize__Fv -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the largest transient data size among the sensor dog's states, adds the
 * state machine's own, and stores and returns the total rounded up to 4 bytes.
 */

extern int GetTransientDataSize__23SensorDogState_JumpDown(void);
extern int GetTransientDataSize__14TangleVineTrap(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L01_0026C7CC;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int SensorDog_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, GetTransientDataSize__23SensorDogState_JumpDown());
    AddState(&size, GetTransientDataSize__14TangleVineTrap());
    AddState(&size, 0xC);
    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;
    D_L01_0026C7CC = total;
    return total;
}

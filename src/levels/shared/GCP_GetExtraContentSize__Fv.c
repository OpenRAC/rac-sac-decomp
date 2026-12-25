/* GCP_GetExtraContentSize__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the size of the memory that the states of the giant player share: the
 * largest of the states, plus what the state machine needs, rounded up to a word.
 * States without data take part with a size of zero, which is stored and never
 * changes the result.
 */

extern int GetTransientDataSize__19WeaponPullOutSynced(void);
extern int GetTransientDataSize__16WeaponFireSynced(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L05_002032D8;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int GCP_GetExtraContentSize__Fv(void)
{
    int size = 0;
    int total;

    AddState(&size, 0);
    AddState(&size, 0);
    AddState(&size, GetTransientDataSize__19WeaponPullOutSynced());
    AddState(&size, GetTransientDataSize__16WeaponFireSynced());
    AddState(&size, 0);
    total = (size + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;
    D_L05_002032D8 = total;
    return total;
}

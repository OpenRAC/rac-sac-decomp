/* HenchbotHS_GetExtraContentSize__Fv -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the size of the largest transient data of the henchbot's states, adds the
 * extra size of the state machine, rounds the sum up to a multiple of four and records it.
 * Each of the twelve state sizes, the zero and the repeated ones included, is stored in a
 * temporary value that is never read again.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L15_00259724;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int HenchbotHS_GetExtraContentSize__Fv(void)
{
    int size = 0;

    AddState(&size, 4);
    AddState(&size, 0x10);
    AddState(&size, 0x10);
    AddState(&size, 4);
    AddState(&size, 0xC);
    AddState(&size, 0x2C);
    AddState(&size, 0x2C);
    AddState(&size, 0);
    AddState(&size, 0x30);
    AddState(&size, 0x30);
    AddState(&size, 4);
    AddState(&size, 0x64);
    return D_L15_00259724 = (size + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;
}

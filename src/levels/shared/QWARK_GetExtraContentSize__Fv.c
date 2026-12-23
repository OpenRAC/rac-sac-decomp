/* QWARK_GetExtraContentSize__Fv -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the largest transient data any state of Qwark's two state machines
 * needs, stores the 4-byte-aligned size of each and returns their sum.
 */

extern int GetTransientDataSize__9QwarkJump(void);
extern unsigned int GetTransientDataSize__5Punch(void);
extern unsigned int GetTransientDataSize__10StrafeBack(void);
extern int GetTransientDataSize__24WeaponFireStreaming3Part(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L11_0028567C;
extern int D_L11_00285680;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows a machine's transient data size to what one state needs. */
static __inline__ void AddState(int *size, int needed)
{
    *size = *Max(size, &needed);
}

int QWARK_GetExtraContentSize__Fv(void)
{
    int bodySize = 0;
    int weaponSize;
    int weaponTotal;

    AddState(&bodySize, 0);
    AddState(&bodySize, 0);
    AddState(&bodySize, 0);
    AddState(&bodySize, 0);
    AddState(&bodySize, GetTransientDataSize__9QwarkJump());
    AddState(&bodySize, 0);
    AddState(&bodySize, 0);
    AddState(&bodySize, 0);
    AddState(&bodySize, GetTransientDataSize__5Punch());
    AddState(&bodySize, GetTransientDataSize__5Punch());
    AddState(&bodySize, GetTransientDataSize__5Punch());
    AddState(&bodySize, GetTransientDataSize__10StrafeBack());
    AddState(&bodySize, 0);
    D_L11_0028567C = (bodySize + GetTransientDataExtraSize__12StateMachine() + 3) & -4;

    weaponSize = 0;
    AddState(&weaponSize, 0);
    AddState(&weaponSize, 0);
    AddState(&weaponSize, 0);
    AddState(&weaponSize, 0);
    AddState(&weaponSize, GetTransientDataSize__24WeaponFireStreaming3Part());
    AddState(&weaponSize, 0);
    AddState(&weaponSize, 0);
    weaponTotal = (weaponSize + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
    D_L11_00285680 = weaponTotal;

    return D_L11_0028567C + weaponTotal;
}

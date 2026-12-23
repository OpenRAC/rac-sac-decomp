/* CLANK_GetExtraContentSize__Fv -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clank has two state machines, one for his moves and one for his weapons. For
 * each, takes the largest transient data size of its states, adds what the
 * machine itself needs, rounds up to 4 bytes and records the result; returns
 * the sum of both.
 */

extern int GetTransientDataSize__10DoubleJump(void);
extern int GetTransientDataSize__5Glide(void);
extern int GetTransientDataSize__5Punch(void);
extern int GetTransientDataSize__19ClankSuperKickBlast(void);
extern int GetTransientDataSize__4Idle(void);
extern int GetTransientDataSize__9LedgeGrab(void);
extern int GetTransientDataSize__10StrafeBack(void);
extern int GetTransientDataSize__11MissionFail(void);
extern int GetTransientDataSize__15MissionFailFall(void);
extern int GetTransientDataSize__15StealthTakeDown(void);
extern int GetTransientDataSize__17ClankAerialAttack(void);
extern int GetTransientDataSize__8Disguise(void);
extern int GetTransientDataSize__11ClankBounce(void);
extern int GetTransientDataSize__10ClankDrown(void);
extern int GetTransientDataSize__24WeaponFireStreaming3Part(void);
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L01_0026B3C4;
extern int D_L01_0026B3C8;

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

/* Grows *size to the size of one more state's data. */
static __inline__ void Reserve(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

static __inline__ int MoveStatesSize(void)
{
    int size = 0;

    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__10DoubleJump());
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__5Glide());
    Reserve(&size, GetTransientDataSize__5Punch());
    Reserve(&size, GetTransientDataSize__5Punch());
    Reserve(&size, GetTransientDataSize__5Punch());
    Reserve(&size, GetTransientDataSize__19ClankSuperKickBlast());
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__4Idle());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__9LedgeGrab());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__10StrafeBack());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__11MissionFail());
    Reserve(&size, GetTransientDataSize__15MissionFailFall());
    Reserve(&size, GetTransientDataSize__15StealthTakeDown());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__17ClankAerialAttack());
    Reserve(&size, GetTransientDataSize__8Disguise());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__11ClankBounce());
    Reserve(&size, GetTransientDataSize__10ClankDrown());
    Reserve(&size, 0);
    return (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
}

static __inline__ int WeaponStatesSize(void)
{
    int size = 0;

    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__24WeaponFireStreaming3Part());
    Reserve(&size, 0);
    Reserve(&size, 0);
    Reserve(&size, GetTransientDataSize__5Punch());
    Reserve(&size, GetTransientDataSize__5Punch());
    return (size + GetTransientDataExtraSize__12StateMachine() + 3) & -4;
}

int CLANK_GetExtraContentSize__Fv(void)
{
    D_L01_0026B3C4 = MoveStatesSize();
    D_L01_0026B3C8 = WeaponStatesSize();
    return D_L01_0026B3C4 + D_L01_0026B3C8;
}

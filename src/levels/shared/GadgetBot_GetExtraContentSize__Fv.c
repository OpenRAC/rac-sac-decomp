/* GadgetBot_GetExtraContentSize__Fv -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how many extra bytes a gadget bot needs for the transient data of its two
 * state machines, the bot's own and the player's: the largest state of each, plus the
 * shared part, rounded up to four bytes.
 *
 * The last state size is applied to the bot's maximum after the bot's total was
 * stored, so it has no effect; the retail code does the same.
 */

extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L04_00289A34;          /* size for the bot's own states */
extern int D_L04_00289A38;          /* size for the player's states */

static __inline__ const int *Max(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ void AddState(int *size, int stateSize)
{
    *size = *Max(size, &stateSize);
}

int GadgetBot_GetExtraContentSize__Fv(void)
{
    int botSize = 0;

    AddState(&botSize, 0x0);
    AddState(&botSize, 0x24);
    AddState(&botSize, 0x4);
    AddState(&botSize, 0xC);
    AddState(&botSize, 0x4);
    AddState(&botSize, 0x0);
    AddState(&botSize, 0x0);
    AddState(&botSize, 0x3C);
    AddState(&botSize, 0x40);
    AddState(&botSize, 0x24);
    AddState(&botSize, 0x94);
    AddState(&botSize, 0x1);
    AddState(&botSize, 0x8);
    AddState(&botSize, 0x1C);
    AddState(&botSize, 0x0);
    AddState(&botSize, 0x1C);
    D_L04_00289A34 = (botSize + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;

    {
        int playerSize = 0;
        int total;

        AddState(&playerSize, 0x0);
        AddState(&playerSize, 0x24);
        AddState(&playerSize, 0x4);
        AddState(&playerSize, 0x20);
        AddState(&playerSize, 0x0);
        AddState(&playerSize, 0x10);
        AddState(&playerSize, 0x10);
        AddState(&playerSize, 0x3C);
        AddState(&playerSize, 0x0);
        AddState(&playerSize, 0x0);
        AddState(&playerSize, 0x24);
        AddState(&playerSize, 0x94);
        AddState(&playerSize, 0x1);
        AddState(&playerSize, 0x0);
        AddState(&botSize, 0x14);  /* counted for the bot, after its total was stored */
        total = (playerSize + GetTransientDataExtraSize__12StateMachine() + 3) & ~3;
        D_L04_00289A38 = total;
        return total + D_L04_00289A34;
    }
}

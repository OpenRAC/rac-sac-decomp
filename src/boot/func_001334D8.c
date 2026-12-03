struct Substate {
    unsigned char reserved_00[0x1C];
    int field_1c;
    unsigned char reserved_20[0x100];
    int field_120;
};

struct StateEntry {
    unsigned char reserved[4];
    const struct Substate *substate;
};

extern const struct StateEntry *D_001B7E50;

int func_001334D8(int *first, int *second)
{
    if (first != 0)
        *first = D_001B7E50->substate->field_1c;
    if (second != 0)
        *second = D_001B7E50->substate->field_120;
    return 0;
}

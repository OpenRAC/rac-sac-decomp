/* func_00148860 -- 168 bytes.
 *
 * Constructs a unit of the sound mixer: the base plug-in with its list node and the
 * pointer to the global state, three lists, and its first values. The unit starts
 * with a gain of 1 at 44,100 Hz.
 */

struct Global;

extern "C" {
extern Global *D_001B7E50;
}

class LinkedListNode {
public:
    LinkedListNode() { func_0013DA78(); }
    void func_0013DA78();
    LinkedListNode *mNext, *mPrevious;
    void *mData;
};

class PriorityNode : public LinkedListNode {
public:
    PriorityNode() { func_00145588(); }
    void func_00145588();
    unsigned int mPriority;
};

class Plugin : public PriorityNode {
public:
    int unk_10;
    Global *mGlobal;
    Plugin() { mGlobal = D_001B7E50; }
    virtual int Release();
};

class DSPI : public Plugin {
public:
    DSPI();
    virtual int Release();
    char pad_1C[0x10];
    LinkedListNode unk_2C;
    LinkedListNode unk_38;
    int unk_44, unk_48, unk_4C, unk_50;
    short unk_54, unk_56;
    char pad_58[0x60];
    LinkedListNode unk_B8;
    char pad_C4[0x24];
    float unk_E8, unk_EC;
    int unk_F0, unk_F4, unk_F8;
    char pad_FC[8];
    int unk_104;
};

DSPI::DSPI()
{
    unk_54 = -1;
    unk_E8 = 1.0f;
    unk_EC = 44100.0f;
    unk_F4 = 128;
    unk_F8 = 0;
    unk_4C = 0;
    unk_104 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_56 = 0;
    unk_F0 = 0;
}

/* func_00174C28 -- 124 bytes.
 *
 * Constructs the sound output of the console: the base plug-in with its list node
 * and the pointer to the global state, a list, and its first values.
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

class OutputPs2 : public Plugin {
public:
    OutputPs2();
    virtual int Release();
    char pad_1C[0x10];
    int unk_2C, unk_30, unk_34, unk_38, unk_3C, unk_40, unk_44, unk_48, unk_4C, unk_50;
    char pad_54[0x34];
    LinkedListNode mList;
};

OutputPs2::OutputPs2()
{
    unk_2C = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_3C = 0;
    unk_40 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 1;
}

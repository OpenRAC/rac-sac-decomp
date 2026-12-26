/* func_00163A18 -- 144 bytes.
 *
 * Constructs a sound codec: the base plug-in with its list node and the pointer to
 * the global state, the list node of the sound description, three handlers and two
 * cleared fields.
 */

struct Global;
struct PluginState;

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

extern "C" {
extern int func_001638A0(void *handle, void *buffer, unsigned int count, unsigned int *read);
extern int func_001638C8(int first, int second);
extern int func_001638E8(PluginState *plugin, int type, const char *name, const void *data, unsigned int size,
                         int dataType, int mode);
}

class Description {
public:
    int unk_00[12];
    PriorityNode mNode;         /* 0x30 */
    int unk_40[12];
};

class Codec : public Plugin {
public:
    Codec();
    virtual int Release();
    char pad_1C[0x14];
    int (*mRead)(void *handle, void *buffer, unsigned int count, unsigned int *read);  /* 0x30 */
    int (*mSeek)(int first, int second);  /* 0x34 */
    int (*mAddTag)(PluginState *plugin, int type, const char *name, const void *data, unsigned int size,
                   int dataType, int mode);  /* 0x38 */
    char pad_3C[8];
    int unk_44;
    Description mDescription;   /* 0x48 */
    char pad_B8[0x40];
    void *mTags;                /* 0xF8 */
};

Codec::Codec()
{
    mRead = func_001638A0;
    mSeek = func_001638C8;
    mAddTag = func_001638E8;
    unk_44 = 0;
    mTags = 0;
}

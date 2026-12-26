/* func_0016D0C8 -- 472 bytes.
 *
 * Creates a codec from its description. The memory has the size that the
 * description asks for, and at least that of a plain codec. The description is
 * copied into the codec, and a codec without a function for the format of the
 * sound gets the default one. Returns 37 without a description or a place for
 * the result, 43 without memory, otherwise 0. The retail code tests the new
 * memory for null before constructing the codec and again afterwards.
 */

typedef unsigned int size_t;

struct Pools {
    int unk_00;
    void *pool;                 /* 0x4 */
};

extern "C" {
struct Description;
struct PluginState;
class Codec;

extern Pools *D_001B7E50;
extern const char D_00202428[];
extern void func_0013DA78(void *node);
extern void func_00145588(void *node);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_00163918(void *self, int index, void *record);
extern int func_001638A0(void *handle, void *buffer, unsigned int count, unsigned int *read);
extern int func_001638C8(int first, int second);
extern int func_001638E8(PluginState *plugin, int type, const char *name, const void *data, unsigned int size,
                         int dataType, int mode);
int func_0016D0C8(void *self, const Description *description, Codec **result);
}

inline void *operator new(size_t, void *memory) throw()
{
    return memory;
}

class Node {
public:
    Node()
    {
        func_0013DA78(this);
        func_00145588(this);
    }

    Node *next;                 /* 0x0 */
    Node *previous;             /* 0x4 */
    void *data;                 /* 0x8 */
    unsigned int priority;      /* 0xC */
};

struct Description {
    int unk_00[11];             /* 0x00 */
    int (*getWaveFormat)(void *self, int index, void *record);  /* 0x2C */
    Node node;                  /* 0x30 */
    int unk_40;                 /* 0x40 */
    unsigned int size;          /* 0x44 */
    int unk_48[10];             /* 0x48 */
};                              /* 0x70 */

/* What codecs, outputs and effects have in common. */
class Plugin : public Node {
public:
    Plugin() { pools = D_001B7E50; }
    virtual int release();

    int unk_10;                 /* 0x10 */
    Pools *pools;               /* 0x14 */
};                              /* 0x1C, with the pointer to the virtual functions */

class Codec : public Plugin {
public:
    Codec()
    {
        unk_30 = func_001638A0;
        unk_34 = func_001638C8;
        unk_38 = func_001638E8;
        unk_44 = 0;
        tags = 0;
    }
    virtual int release();

    char pad_1C[0x14];
    int (*unk_30)(void *handle, void *buffer, unsigned int count, unsigned int *read);  /* 0x30 */
    int (*unk_34)(int first, int second);  /* 0x34 */
    int (*unk_38)(PluginState *plugin, int type, const char *name, const void *data, unsigned int size,
                  int dataType, int mode);  /* 0x38 */
    char pad_3C[0x8];
    int unk_44;                 /* 0x44 */
    Description description;    /* 0x48 */
    char pad_B8[0x40];
    void *tags;                 /* 0xF8 */
    char pad_FC[0x8];
};                              /* 0x104 */

int func_0016D0C8(void *self, const Description *description, Codec **result)
{
    unsigned int size;
    Codec *codec;

    if (!description || !result) return 37;

    size = description->size;
    if (size < sizeof(Codec)) size = sizeof(Codec);
    codec = new (func_00139130(D_001B7E50->pool, size, D_00202428, 1395, 0)) Codec;
    if (!codec) return 43;

    codec->description = *description;
    *result = codec;
    if (!codec->description.getWaveFormat) codec->description.getWaveFormat = func_00163918;
    return 0;
}

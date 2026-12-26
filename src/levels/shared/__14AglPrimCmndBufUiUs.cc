/* __14AglPrimCmndBufUiUs -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a command buffer: allocates the memory of the commands, aligned to 16 bytes, starts
 * with an empty vertex buffer and a cleared state, then gives the vertex buffer room for the
 * vertices, 24 bytes each. There is one vertex buffer, but the retail code goes through it as an
 * array, with a loop that runs once in both places.
 */

extern "C" unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int size, unsigned int alignment);
extern "C" void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

class AgxBuffer {
public:
    void *data;                             /* 0x00 */
    unsigned int size : 28;                 /* 0x04 */
    unsigned int usage : 3;
    unsigned int external : 1;

    AgxBuffer()
    {
        data = 0;
        size = 0;
        external = 0;
        usage = 1;
    }

    void Alloc(unsigned int size, unsigned int alignment);
};

class PrimState {
public:
    short field_0;                          /* 0x00 */
    short field_2;                          /* 0x02 */
    short field_4;                          /* 0x04 */
    short field_6;                          /* 0x06 */

    PrimState()
    {
        field_0 = 0;
        field_2 = 0;
        field_4 = 0;
        field_6 = 0;
    }
};

/* The memory that the commands are written to. */
class CommandMemory {
public:
    char *current;                          /* 0x00 */
    char *end;                              /* 0x04 */
    unsigned int size;                      /* 0x08 */
    char *start;                            /* 0x0C */
    char *last;                             /* 0x10 */

    CommandMemory(unsigned int bytes)
    {
        size = ApeAlign__H1ZUi_X01Ui_X01(bytes, 16);

        char *memory = (char *)_Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);

        current = memory;
        end = memory + size;
        last = memory;
        start = memory;
    }
};

class AglPrimCmndBuf : public CommandMemory {
public:
    AgxBuffer buffers[1];                   /* 0x14 */
    unsigned short numVerts;                /* 0x1C */
    unsigned char field_1E;                 /* 0x1E */
    unsigned char field_1F;                 /* 0x1F */
    char pad_20[0x64];
    PrimState state;                        /* 0x84 */

    AglPrimCmndBuf(unsigned int size, unsigned short numVerts);
    void Reset();
};

AglPrimCmndBuf::AglPrimCmndBuf(unsigned int size, unsigned short numVerts)
    : CommandMemory(size), numVerts(numVerts), field_1E(0), field_1F(0)
{
    unsigned int bytes = this->numVerts * 24;
    unsigned int i;

    for (i = 0; i < 1; i++)
        buffers[i].Alloc(bytes, 64);
    Reset();
}

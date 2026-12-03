/* FE.REL 0x073700, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x073704.
 * The linked body is 164 bytes for a 168-byte range. Recover the original
 * ordering of the default-capacity expression and registration.
 */

/* Initialize the topology manager and register its IFF handlers. */

struct CReader;

struct TopologyState {
    unsigned int count;
    unsigned int capacity;
    void *items;
    unsigned int unknown;
};

typedef int (*IFFCallback)(struct CReader *reader, void *data);

extern short D_FE_2253BE;
extern struct TopologyState *D_FE_108DC0;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int ContainerIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv(struct CReader *reader, void *data);
extern int LoadHdrIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv(struct CReader *reader, void *data);
extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(
    unsigned int id, IFFCallback callback, const char *name, const char *description, int enabled);

void Initialize__14AglTopologyMgr(void)
{
    int requested = D_FE_2253BE;
    int capacity = requested ? (requested > 0 ? requested : 0) : 0x400;
    struct TopologyState *state = _Alloc__6ApeMemUi10ApeMemPooli(16, 0, 16);

    state->count = 0;
    state->capacity = capacity;
    state->items = 0;
    D_FE_108DC0 = state;
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(
        0x4853454D, ContainerIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(
        0x4848534D, LoadHdrIFFCB__14AglTopologyMgrRQ23IFF7CReaderPv, 0, 0, 1);
}

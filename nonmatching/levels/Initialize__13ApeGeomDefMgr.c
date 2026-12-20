/* Initialize__13ApeGeomDefMgr -- 200 bytes. FE.REL 0x0B1D00 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * split or disguised expression: capacity = 0; if (setting >= 1) { capacity
 * = setting; } nested in if (setting != 0).
 *
 * Creates the geometry definition manager record (capacity taken from a
 * level setting, defaulting to 0x400), then registers its three IFF chunk
 * callbacks.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct CReader;

struct GeomDefMgrRecord {
    void *head;             /* 0x00 */
    unsigned int capacity;  /* 0x04 */
    void *tail;             /* 0x08 */
};

extern short D_FE_002253CE;
extern struct GeomDefMgrRecord *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id,
    int (*cb)(struct CReader *, void *), const char *a, const char *b, int flag);
extern int ContainerIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadHdrIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);
extern int LoadLODIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv(struct CReader *r, void *data);

void Initialize__13ApeGeomDefMgr(void)
{
    unsigned int capacity;
    struct GeomDefMgrRecord *rec;
    struct GeomDefMgrRecord **slot;
    short setting;

    setting = D_FE_002253CE;
    if (setting != 0) {
        capacity = 0;
        if (setting >= 1) {
            capacity = setting;
        }
    } else {
        capacity = 0x400;
    }

    slot = &_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
    rec = _Alloc__6ApeMemUi10ApeMemPooli(0x10, 0, 0x10);
    rec->capacity = capacity;
    rec->head = 0;
    rec->tail = 0;
    *slot = rec;

    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x424F4547,
        ContainerIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x484F4547,
        LoadHdrIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x444F4C47,
        LoadLODIFFCB__13ApeGeomDefMgrRQ23IFF7CReaderPv, 0, 0, 1);
}

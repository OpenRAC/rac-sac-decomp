/* Serialize__16ApePointInstanceRQ33IFF5Point6Header -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the point like any other object, then gives it the default definition if the file
 * named none.
 */

typedef struct ApePointDef ApePointDef;
typedef struct Header Header;
typedef struct ApePointInstance ApePointInstance;

/* An entry of a virtual table: the adjustment of the object and the function. */
typedef struct VirtualSetDefinition {
    short offset;
    short index;
    int (*call)(void *self, ApePointDef *definition);
} VirtualSetDefinition;

typedef struct ApePointInstanceVtable {
    char pad_00[0x48];
    VirtualSetDefinition setDefinition;     /* 0x48 */
} ApePointInstanceVtable;

struct ApePointInstance {
    char pad_00[0xC];
    const ApePointInstanceVtable *vtable;   /* 0x0C */
    char pad_10[0xBC];
    ApePointDef *definition;                /* 0xCC */
};

extern int Serialize__6ApeObjRQ33IFF3Obj6Header(ApePointInstance *self, Header *header);
extern ApePointDef *GetDefault__14ApePointDefMgr(void);

void Serialize__16ApePointInstanceRQ33IFF5Point6Header(ApePointInstance *self, Header *header)
{
    Serialize__6ApeObjRQ33IFF3Obj6Header(self, header);
    if (self->definition == 0) {
        const VirtualSetDefinition *entry = &self->vtable->setDefinition;

        entry->call((char *)self + entry->offset, GetDefault__14ApePointDefMgr());
    }
}

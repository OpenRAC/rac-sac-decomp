/* Serialize__16ApePointInstanceRQ33IFF5Point6Header -- 100 bytes. FE.REL 0x0BCB48 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1E; 2 of 25 words differ.
 * Only the null test of the link field differs: the attempt loads it into
 * one register, retail into another, which also changes the branch operand.
 * Register allocation at that test; everything else is identical.
 *
 * Serializes the base object, then, when the instance has no pointer at its
 * link slot, calls the point definition's link callback with the adjusted
 * object and the default point definition.
 *
 * Reopen when a matching sibling serializer's source is available to
 * compare how the link field is declared and tested, since a different
 * declared type for the field could change which register the null test
 * uses. Retail reads the field after the base serializer call, so do not
 * hold it in a local across that call.
 */
struct ApePointInstance {
    char pad_00[0x0C];                  /* 0x00 */
    char *def_0C;                       /* 0x0C point definition */
    char pad_10[0xBC];                  /* 0x10 */
    unsigned int ptr_CC;                /* 0xCC */
};

struct ApePointDefLink {
    short offset00;                     /* 0x00 (0x48 in the definition) */
    short pad_02;                       /* 0x02 */
    void (*fn04)(void *self, void *arg);    /* 0x04 (0x4C in the definition) */
};

extern void Serialize__6ApeObjRQ33IFF3Obj6Header(void *self, void *header);
extern void *GetDefault__14ApePointDefMgr(void);

void Serialize__16ApePointInstanceRQ33IFF5Point6Header(struct ApePointInstance *self, void *header)
{
    Serialize__6ApeObjRQ33IFF3Obj6Header(self, header);
    if (self->ptr_CC == 0) {
        struct ApePointDefLink *link = (struct ApePointDefLink *)(self->def_0C + 0x48);
        short offset = link->offset00;

        link->fn04((char *)self + offset, GetDefault__14ApePointDefMgr());
    }
}

/* GetConstrainer__17AglEmitProperties -- 192 bytes. FE.REL 0x076510 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x54; 7 of 48 words differ.
 * Everything up to the constructor stores matches. There, retail
 * materialises the vtable address first, then the float constant, then the
 * small count constant in the other temporary, while the attempt loads the
 * float constant first and then assigns the vtable and the count to the
 * opposite temporaries, so the stores use swapped registers. Mismatch
 * class: register allocation with instruction ordering.
 *
 * Returns the emitter's particle constrainer, creating a default one in the
 * slot when it is empty, and logging a warning about the missing
 * constrainer unless the properties are flagged to suppress it.
 *
 * Reopen with the constructor field stores reordered in the source so the
 * count is written before the vtable (the retail store order is count,
 * vtable, scale, zero), or with the constructor moved into an inline helper
 * so the vtable address is computed before the float constant.
 */
typedef struct AglPtlConstrainerNew {
    unsigned char pad_00[0x4];          /* 0x00 */
    short count;                       /* 0x04 */
    const void *vtable;                /* 0x08 */
    unsigned int zero;                 /* 0x0C */
    float scale;                       /* 0x10 */
    unsigned char pad_14[0x1C];        /* 0x14 */
} AglPtlConstrainerNew;

typedef struct AglEmitPropertiesGC {
    unsigned char pad_00[0x26];        /* 0x00 */
    unsigned short flags;              /* 0x26 */
    unsigned char pad_28[0x44];        /* 0x28 */
    void *constrainer;                 /* 0x6C */
} AglEmitPropertiesGC;

extern char _vt$17AglPtlConstrainer[];
extern char D_FE_00129770[];
extern char D_FE_00126D70[];
extern void *Make__9ApeStringPCce(const char *fmt, const char *arg);
extern void Warn__6ApeLogPCce(void *message);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(void *ref, void *value);

void *GetConstrainer__17AglEmitProperties(AglEmitPropertiesGC *self)
{
    void **ref = &self->constrainer;

    if (self->constrainer == 0) {
        AglPtlConstrainerNew *created;
        int i;

        if (!(self->flags & 1)) {
            Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_00129770, D_FE_00126D70));
        }

        created = BucketAlloc__6ApeMemUi(0x30);
        created->vtable = _vt$17AglPtlConstrainer;
        created->count = 1;
        created->scale = 1.0f;
        created->zero = 0;

        i = 0;
        do {
            i--;
        } while (i != -1);

        __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(ref, created);
    }
    return self->constrainer;
}

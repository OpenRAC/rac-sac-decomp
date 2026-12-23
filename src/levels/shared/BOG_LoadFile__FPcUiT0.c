/* BOG_LoadFile__FPcUiT0 -- 1272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the header of a loaded BOG file, allocates the runtime directory and
 * fills it with the file's tables, turning every file offset into a pointer.
 * Returns whether the file was accepted.
 */

typedef struct BogHeader {
    char magic[4];               /* 0x00 */
    int version;                 /* 0x04 */
    unsigned int size;           /* 0x08 */
    char pad_0C[4];
    unsigned int id;             /* 0x10 */
    unsigned int offsetA;        /* 0x14 */
    unsigned int countA;         /* 0x18 */
    unsigned int offsetB;        /* 0x1C */
    unsigned int countB;         /* 0x20 */
    unsigned int offsetH;        /* 0x24 */
    unsigned int countH;         /* 0x28 */
    unsigned int offsetG;        /* 0x2C */
    unsigned int countG;         /* 0x30 */
    unsigned int offsetI;        /* 0x34 */
    unsigned int countI;         /* 0x38 */
    unsigned int offsetJ;        /* 0x3C */
    unsigned int countJ;         /* 0x40 */
    unsigned int offsetK;        /* 0x44 */
    unsigned int countK;         /* 0x48 */
    unsigned int offsetL;        /* 0x4C */
    unsigned int countL;         /* 0x50 */
    unsigned int offsetE;        /* 0x54 */
    unsigned int countE;         /* 0x58 */
    unsigned int offsetF;        /* 0x5C */
    unsigned int countF;         /* 0x60 */
    unsigned int offsetC;        /* 0x64 */
    unsigned int countC;         /* 0x68 */
    unsigned int offsetD;        /* 0x6C */
    unsigned int countD;         /* 0x70 */
} BogHeader;

/* Pointers inside the tables are file offsets until the file is loaded. */
typedef struct EntryC {
    char pad_00[0x10];
    char *data;                  /* 0x10 */
    char pad_14[4];
} EntryC;

typedef struct EntryG {
    char pad_00[4];
    char *unk_04;                /* 0x04 */
    char *unk_08;                /* 0x08 */
    char *unk_0C;                /* 0x0C */
    char pad_10[0x40];
} EntryG;

typedef struct EntryI {
    char pad_00[0x40];
    char *unk_40;                /* 0x40 */
    char pad_44[0x10];
    char *unk_54;                /* 0x54 */
    char pad_58[0x28];
} EntryI;

typedef struct EntryK {
    char pad_00[0xC];
    char *data;                  /* 0x0C */
} EntryK;

typedef struct EntryL {
    char pad_00[4];
    char *unk_04;                /* 0x04 */
    char *unk_08;                /* 0x08 */
    char pad_0C[0xC];
} EntryL;

typedef struct UberBOG {
    unsigned int id;             /* 0x00 */
    char *tableA;                /* 0x04 */
    unsigned int countA;         /* 0x08 */
    char *tableB;                /* 0x0C */
    unsigned int countB;         /* 0x10 */
    EntryC *tableC;              /* 0x14 */
    unsigned int countC;         /* 0x18 */
    char *tableD;                /* 0x1C */
    unsigned int countD;         /* 0x20 */
    EntryC *tableE;              /* 0x24 */
    unsigned int countE;         /* 0x28 */
    char *tableF;                /* 0x2C */
    unsigned int countF;         /* 0x30 */
    EntryG *tableG;              /* 0x34 */
    unsigned int countG;         /* 0x38 */
    char *tableH;                /* 0x3C */
    unsigned int countH;         /* 0x40 */
    EntryI *tableI;              /* 0x44 */
    unsigned int countI;         /* 0x48 */
    char *tableJ;                /* 0x4C */
    unsigned int countJ;         /* 0x50 */
    EntryK *tableK;              /* 0x54 */
    unsigned int countK;         /* 0x58 */
    EntryL *tableL;              /* 0x5C */
    unsigned int countL;         /* 0x60 */
    char pad_64[0xC];
} UberBOG;

typedef struct UberBOGRef {
    UberBOG *bog;
} UberBOGRef;

typedef struct BogDataRef {
    char *data;
} BogDataRef;

extern UberBOGRef G_UberBOG;
extern BogDataRef G_bogDataTop;

extern int memcmp(const void *a, const void *b, unsigned int n);
extern void *memset(void *dst, int value, unsigned int size);
extern void _Free__6ApeMemPv10ApeMemPool(void *mem, int pool);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

int BOG_LoadFile__FPcUiT0(char *data, unsigned int size, char *name)
{
    BogHeader *header = (BogHeader *)data;
    int loaded = 0;

    if (memcmp(header->magic, "BOG ", 4) == 0 && header->version == 0x3A) {
        if (header->size <= sizeof(BogHeader)) {
            loaded = 1;
        } else {
            G_bogDataTop.data = data;
            if (G_UberBOG.bog != 0) {
                _Free__6ApeMemPv10ApeMemPool(G_UberBOG.bog, 0);
            }
            G_UberBOG.bog = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(UberBOG), 0, 16);
            if (G_UberBOG.bog != 0) {
                memset(G_UberBOG.bog, 0, sizeof(UberBOG));
                G_UberBOG.bog->id = header->id | 0xFF000000;

                G_UberBOG.bog->countA = header->countA;
                if (header->countA != 0) {
                    G_UberBOG.bog->tableA = G_bogDataTop.data + header->offsetA;
                }
                G_UberBOG.bog->countB = header->countB;
                if (header->countB != 0) {
                    G_UberBOG.bog->tableB = G_bogDataTop.data + header->offsetB;
                }

                G_UberBOG.bog->countC = header->countC;
                G_UberBOG.bog->countD = header->countD;
                if (header->countC != 0) {
                    G_UberBOG.bog->tableC = (EntryC *)(G_bogDataTop.data + header->offsetC);
                    G_UberBOG.bog->tableD = G_bogDataTop.data + header->offsetD;
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countC; i++) {
                            EntryC *entry = &G_UberBOG.bog->tableC[i];

                            if (entry->data != 0) {
                                entry->data = G_bogDataTop.data + (unsigned int)entry->data;
                            }
                        }
                    }
                }

                if (header->countE != 0) {
                    G_UberBOG.bog->tableE = (EntryC *)(G_bogDataTop.data + header->offsetE);
                    G_UberBOG.bog->tableF = G_bogDataTop.data + header->offsetF;
                    G_UberBOG.bog->countE = header->countE;
                    G_UberBOG.bog->countF = header->countF;
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countE; i++) {
                            EntryC *entry = &G_UberBOG.bog->tableE[i];

                            if (entry->data != 0) {
                                entry->data = G_bogDataTop.data + (unsigned int)entry->data;
                            }
                        }
                    }
                }

                G_UberBOG.bog->countH = header->countH;
                G_UberBOG.bog->countG = header->countG;
                G_UberBOG.bog->countI = header->countI;
                if (header->countI != 0) {
                    G_UberBOG.bog->tableH = header->countH != 0 ? G_bogDataTop.data + header->offsetH : 0;
                    G_UberBOG.bog->tableG = (EntryG *)(G_bogDataTop.data + header->offsetG);
                    G_UberBOG.bog->tableI = (EntryI *)(G_bogDataTop.data + header->offsetI);
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countG; i++) {
                            EntryG *entry = &G_UberBOG.bog->tableG[i];

                            if (entry->unk_04 != 0) {
                                entry->unk_04 = G_bogDataTop.data + (unsigned int)entry->unk_04;
                            }
                            if (entry->unk_08 != 0) {
                                entry->unk_08 = G_bogDataTop.data + (unsigned int)entry->unk_08;
                            }
                            if (entry->unk_0C != 0) {
                                entry->unk_0C = G_bogDataTop.data + (unsigned int)entry->unk_0C;
                            }
                        }
                    }
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countI; i++) {
                            EntryI *entry = &G_UberBOG.bog->tableI[i];

                            entry->unk_40 = G_bogDataTop.data + (unsigned int)entry->unk_40;
                            if (entry->unk_54 != 0) {
                                entry->unk_54 = G_bogDataTop.data + (unsigned int)entry->unk_54;
                            }
                        }
                    }
                }

                G_UberBOG.bog->countJ = header->countJ;
                if (header->countJ != 0) {
                    G_UberBOG.bog->tableJ = G_bogDataTop.data + header->offsetJ;
                }

                G_UberBOG.bog->countK = header->countK;
                G_UberBOG.bog->countL = header->countL;
                if (header->countL != 0) {
                    G_UberBOG.bog->tableK = (EntryK *)(G_bogDataTop.data + header->offsetK);
                    G_UberBOG.bog->tableL = (EntryL *)(G_bogDataTop.data + header->offsetL);
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countK; i++) {
                            EntryK *entry = &G_UberBOG.bog->tableK[i];

                            if (entry->data != 0) {
                                entry->data = G_bogDataTop.data + (unsigned int)entry->data;
                            }
                        }
                    }
                    {
                        unsigned int i;

                        for (i = 0; i < G_UberBOG.bog->countL; i++) {
                            EntryL *entry = &G_UberBOG.bog->tableL[i];

                            entry->unk_04 = G_bogDataTop.data + (unsigned int)entry->unk_04;
                            if (entry->unk_08 != 0) {
                                entry->unk_08 = G_bogDataTop.data + (unsigned int)entry->unk_08;
                            }
                        }
                    }
                }
                loaded = 1;
            }
        }
    }
    return loaded;
}

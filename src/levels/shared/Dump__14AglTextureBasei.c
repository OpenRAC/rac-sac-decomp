/* Dump__14AglTextureBasei -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the size, sort number, filter and wrap modes, reference count and name of the
 * texture to the log.
 * The address mode is tested against zero twice, as in the original code, so the
 * third address name is never printed.
 */

typedef struct AglTextureBase {
    short refCount;                         /* 0x00 */
    char pad_02[0xE];
    char name[0x20];                        /* 0x10 */
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    char texture[0x78];                     /* 0x38 */
    int unk_B0;                             /* 0xB0 */
    int sortID;                             /* 0xB4 */
    unsigned short minFilter;               /* 0xB8 */
    unsigned short magFilter;               /* 0xBA */
    unsigned short mipFilter;               /* 0xBC */
    unsigned short wrapU;                   /* 0xBE */
    unsigned short wrapV;                   /* 0xC0 */
    unsigned short wrapW;                   /* 0xC2 */
    unsigned short changed;                 /* 0xC4 */
} AglTextureBase;

enum { FILTER_0 = 0, FILTER_1 = 1, FILTER_2 = 2 };

/* The third address mode has the value of the first one on this machine. */
enum { ADDRESS_0 = 0, ADDRESS_1 = 1, ADDRESS_2 = 0 };

/* The names of the filter modes and of the address modes, and the one for any other. */
extern const char *D_FE_00108B00;
extern const char *D_FE_00108B04;
extern const char *D_FE_00108B08;
extern const char D_FE_00128318[];
extern const char *D_FE_00108B10;
extern const char *D_FE_00108B14;
extern const char *D_FE_00108B18;
extern const char D_FE_001282E0[];        /* "Txr: " */
extern const char D_FE_001282E8[];        /* " W:%4d H=%4d" */
extern const char D_FE_001282F8[];        /* "  Sort:%4d" */
extern const char D_FE_00128308[];        /* "  Filter:" */
extern const char D_FE_00128320[];        /* "Min=%s " */
extern const char D_FE_00128328[];        /* "Mag=%s " */
extern const char D_FE_00128330[];        /* "Mip:%s" */
extern const char D_FE_00128338[];        /* "  Address:" */
extern const char D_FE_00128348[];        /* "U=%s " */
extern const char D_FE_00128350[];        /* "V=%s " */
extern const char D_FE_00128358[];        /* " Refs=%3d" */
extern const char D_FE_00128368[];        /* " 0x%8x %s " */
extern const char D_FE_00128378[];
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

static __inline__ const char *GetFilterName(unsigned short mode)
{
    if (mode == FILTER_0) return D_FE_00108B00;
    if (mode == FILTER_1) return D_FE_00108B04;
    if (mode == FILTER_2) return D_FE_00108B08;
    return D_FE_00128318;
}

static __inline__ const char *GetAddressName(unsigned short mode)
{
    if (mode == ADDRESS_0) return D_FE_00108B10;
    if (mode == ADDRESS_1) return D_FE_00108B14;
    if (mode == ADDRESS_2) return D_FE_00108B18;
    return D_FE_00128318;
}

void Dump__14AglTextureBasei(AglTextureBase *self, int level)
{
    const char *name;

    Printf_NoIndent__6ApeLogPCce(D_FE_001282E0);
    Printf_NoIndent__6ApeLogPCce(D_FE_001282E8, self->width, self->height);
    Printf_NoIndent__6ApeLogPCce(D_FE_001282F8, self->sortID);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128308);
    name = GetFilterName(self->minFilter);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128320, name);
    name = GetFilterName(self->magFilter);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128328, name);
    name = GetFilterName(self->mipFilter);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128330, name);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128338);
    name = GetAddressName(self->wrapU);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128348, name);
    name = GetAddressName(self->wrapV);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128350, name);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128358, self->refCount);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128368, self->hash, self->name);
    Printf_NoIndent__6ApeLogPCce(D_FE_00128378);
}

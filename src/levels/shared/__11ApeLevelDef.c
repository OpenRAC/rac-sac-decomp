/* __11ApeLevelDef -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the definition of a level: empty lists, and the default camera, fog, bloom, blur and
 * shadow settings. The retail code also counts down over the two fog colours without doing anything to
 * them.
 */

typedef struct ApeRGBA {
    unsigned char c[4];
} ApeRGBA;

typedef struct ApeArrayBase {
    void **items;                   /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int growSize : 30;     /* 0x08 */
    unsigned int clear : 1;
    unsigned int flag : 1;
    unsigned short itemSize;        /* 0x0C */
    void *allocator;                /* 0x10 */
} ApeArrayBase;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct ApeLevelDef {
    char name[0x80];
    ApeArrayBase array_80;          /* 0x80 */
    ApeArrayBase atmospherics;      /* 0x94 */
    ApeArrayBase sceneFiles;        /* 0xA8 */
    ApeArrayBase directorFiles;     /* 0xBC */
    ApeArrayBase array_D0;          /* 0xD0 */
    ApeArrayBase array_E4;          /* 0xE4 */
    ApeArrayBase knowledgeScripts;  /* 0xF8 */
    ApeArrayBase settingFiles;      /* 0x10C */
    ApeArrayBase preCacheFiles;     /* 0x120 */
    ApeArrayBase guiFiles;          /* 0x134 */
    ApeArrayBase array_148;         /* 0x148 */
    ApeArrayBase array_15C;         /* 0x15C */
    unsigned char cameraSet;        /* 0x170 */
    float fieldOfView;              /* 0x174 */
    float nearClip;                 /* 0x178 */
    float farClip;                  /* 0x17C */
    ApeRGBA clearColour;            /* 0x180 */
    char pad_184[0xC];
    Vec3 cameraPosition;            /* 0x190 */
    char pad_19C[0x14];
    unsigned char shadowSet;        /* 0x1B0 */
    ApeRGBA shadowColour;           /* 0x1B1 */
    float shadowNear;               /* 0x1B8 */
    float shadowFar;                /* 0x1BC */
    int shadowCount;                /* 0x1C0 */
    int shadowFlags;                /* 0x1C4 */
    char pad_1C8[8];
    Vec3 shadowDirection;           /* 0x1D0 */
    char pad_1DC[4];
    unsigned char fogSet;           /* 0x1E0 */
    unsigned char fogFlags[3];      /* 0x1E1 */
    float fogValues[4];             /* 0x1E4 */
    ApeRGBA fogColours[2];          /* 0x1F4 */
    int fogInts[2];                 /* 0x1FC */
    unsigned char byte_204[2];      /* 0x204 */
    int int_208;                    /* 0x208 */
    ApeRGBA colour_20C;             /* 0x20C */
    unsigned char byte_210[2];      /* 0x210 */
    int int_214;                    /* 0x214 */
    unsigned char byte_218[3];      /* 0x218 */
    int int_21C;                    /* 0x21C */
    ApeRGBA colour_220;             /* 0x220 */
    char pad_224[8];
    unsigned char byte_22C[3];      /* 0x22C */
    int int_230[2];                 /* 0x230 */
    unsigned char byte_238[3];      /* 0x238 */
    int int_23C;                    /* 0x23C */
    unsigned char byte_240[2];      /* 0x240 */
    int int_244[6];                 /* 0x244 */
    ApeRGBA tint;                   /* 0x25C */
    ApeArrayBase mapObjects;        /* 0x260 */
    char settingName[0x80];         /* 0x274 */
    char soundGroupName[0x20];      /* 0x2F4 */
    char includeName[1];            /* 0x314 */
} ApeLevelDef;

extern const ApeRGBA _12ApeRGBAConstWHITE;
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

static __inline__ void ConstructArray(ApeArrayBase *self)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->growSize = 0;
    self->clear = 0;
    self->flag = 0;
    self->allocator = 0;
    self->itemSize = 4;
}

static __inline__ void SetVec3(Vec3 *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

ApeLevelDef *__11ApeLevelDef(ApeLevelDef *self)
{
    int left;
    unsigned char i;

    ConstructArray(&self->array_80);
    ConstructArray(&self->atmospherics);
    ConstructArray(&self->sceneFiles);
    ConstructArray(&self->directorFiles);
    ConstructArray(&self->array_D0);
    ConstructArray(&self->array_E4);
    ConstructArray(&self->knowledgeScripts);
    ConstructArray(&self->settingFiles);
    ConstructArray(&self->preCacheFiles);
    ConstructArray(&self->guiFiles);
    ConstructArray(&self->array_148);
    ConstructArray(&self->array_15C);
    self->cameraSet = 0;
    self->fieldOfView = 55.0f;
    self->nearClip = 1.0f;
    self->farClip = 1000.0f;
    Set__7ApeRGBAUcUcUcUc(&self->clearColour, 0, 0, 0, 0);
    SetVec3(&self->cameraPosition, 0.0f, 0.0f, 0.0f);
    self->shadowSet = 0;
    Set__7ApeRGBAUcUcUcUc(&self->shadowColour, 0xCC, 0xCC, 0xCC, 0xFF);
    self->shadowNear = 1.0f;
    self->shadowFar = 10.0f;
    self->shadowCount = 2;
    self->shadowFlags = 0;
    SetVec3(&self->shadowDirection, 0.0f, -1.0f, 0.0f);
    self->fogSet = 0;
    for (left = 1; left != -1; left--) {
    }
    self->byte_204[0] = 0;
    self->byte_204[1] = 0;
    self->int_208 = 0;
    Set__7ApeRGBAUcUcUcUc(&self->colour_20C, 0, 0, 0, 0);
    self->byte_210[0] = 0;
    self->byte_210[1] = 0;
    self->int_214 = 0;
    self->byte_218[0] = 0;
    self->byte_218[1] = 0;
    self->byte_218[2] = 0;
    self->int_21C = 0;
    Set__7ApeRGBAUcUcUcUc(&self->colour_220, 0, 0, 0, 0);
    self->byte_22C[0] = 0;
    self->byte_22C[1] = 0;
    self->byte_22C[2] = 0;
    self->int_230[0] = 0;
    self->int_230[1] = 0;
    self->byte_238[0] = 0;
    self->byte_238[1] = 0;
    self->byte_238[2] = 0;
    self->int_23C = 0;
    self->byte_240[0] = 0;
    self->byte_240[1] = 0;
    self->int_244[0] = 0;
    self->int_244[1] = 0;
    self->int_244[2] = 0;
    self->int_244[3] = 0;
    self->int_244[4] = 0;
    self->int_244[5] = 0;
    self->tint = _12ApeRGBAConstWHITE;
    ConstructArray(&self->mapObjects);
    self->includeName[0] = 0;
    self->settingName[0] = 0;
    self->soundGroupName[0] = 0;
    self->name[0] = 0;
    for (i = 0; i < 2; i++) {
        self->fogFlags[i] = 0;
    }
    return self;
}

/* LEVELCONFIG_Load__FP11LevelConfigPCc -- 2132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the tables that describe a level's config file (the plain fields,
 * the sound and gadget attributes, the player setup), sets the default
 * values and reads the file. Returns what the config reader returns.
 */

/* The value kinds: -1 group, 0 integer, 1 name, 2 float, 3 boolean, 4 string,
 * 5 vector, 9 list. */

typedef struct CfgAttr {
    const char *name;           /* 0x00 */
    int type;                   /* 0x04 */
    int unk_08;                 /* 0x08 */
    float value;                /* 0x0C */
} CfgAttr;

typedef struct CfgField {
    const char *name;           /* 0x00 */
    void *data;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
    int type;                   /* 0x0C */
    int unk_10[3];              /* 0x10 */
    float min;                  /* 0x1C */
    float max;                  /* 0x20 */
} CfgField;

typedef struct CfgGroup {
    const char *name;           /* 0x00 */
    CfgField *fields;           /* 0x04 */
    int numFields;              /* 0x08 */
    int type;                   /* 0x0C */
    CfgAttr *attrs;             /* 0x10 */
    int numAttrs;               /* 0x14 */
    int unk_18;                 /* 0x18 */
    float min;                  /* 0x1C */
    float max;                  /* 0x20 */
} CfgGroup;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct LevelConfig {
    CfgField fields[8];         /* 0x000 */
    CfgAttr mobyAttrs[1];       /* 0x120 */
    CfgAttr soundAttrs[9];      /* 0x130 */
    CfgField playerFields[3];   /* 0x1C0 */
    CfgAttr gadgetAttrs[2];     /* 0x22C */
    CfgAttr fileAttrs[1];       /* 0x24C */
    CfgGroup groups[6];         /* 0x25C */
    int levelNumber;            /* 0x334 */
    unsigned char multiplayer;  /* 0x338 */
    char *master;               /* 0x33C */
    char *gameplay;             /* 0x340 */
    void *sky;                  /* 0x344 */
    void *segments;             /* 0x348 */
    unsigned char zUp;          /* 0x34C */
    Vec4 colGridCellDim;        /* 0x350 */
    int hitPoints;              /* 0x360 */
    void *ownedArmor;           /* 0x364 */
    char *equippedArmor;        /* 0x368 */
} LevelConfig;

/* The initial contents of every entry; the pointers are filled in below. */
extern const CfgField D_L01_002BAB10;   /* "levelNumber:" */
extern const CfgField D_L01_002BAB48;   /* "multiplayer:" */
extern const CfgField D_L01_002BAB78;   /* "master:" */
extern const CfgField D_L01_002BABB0;   /* "gameplay:" */
extern const CfgField D_L01_002BABE0;   /* "sky:" */
extern const CfgField D_L01_002BAC18;   /* "segments:" */
extern const CfgField D_L01_002BAC48;   /* "Zup:" */
extern const CfgField D_L01_002BAC80;   /* "colGridCellDim:" */
extern const CfgAttr D_L01_002BACB0;    /* "form" */
extern const CfgAttr D_L01_002BACC8;    /* "file" */
extern const CfgAttr D_L01_002BACE0;    /* "class" */
extern const CfgAttr D_L01_002BACF8;    /* "volume" */
extern const CfgAttr D_L01_002BAD10;    /* "speed" */
extern const CfgAttr D_L01_002BAD28;    /* "near" */
extern const CfgAttr D_L01_002BAD40;    /* "far" */
extern const CfgAttr D_L01_002BAD58;    /* "looping" */
extern const CfgAttr D_L01_002BAD78;    /* "priority" */
extern const CfgAttr D_L01_002BAD98;    /* "min_deltat" */
extern const CfgField D_L01_002BADB8;   /* "HitPoints" */
extern const CfgField D_L01_002BADF0;   /* "OwnedArmor" */
extern const CfgField D_L01_002BAE28;   /* "EquippedArmor" */
extern const CfgAttr D_L01_002BAE58;    /* "level" */
extern const CfgAttr D_L01_002BAE70;    /* "mods" */
extern const CfgAttr D_L01_002BAE90;    /* "Signature" */
extern const CfgGroup D_L01_002BAEA0;   /* "default" */
extern const CfgGroup D_L01_002BAED8;   /* "ReservedMobys" */
extern const CfgGroup D_L01_002BAF08;   /* "Sounds" */
extern const CfgGroup D_L01_002BAF40;   /* "PlayerSetup" */
extern const CfgGroup D_L01_002BAF78;   /* "PlayerGadgets" */
extern const CfgGroup D_L01_002BAFA8;   /* "fileAdd" */

extern int CFG_LoadConfig__FPCciP8CfgGroupb(const char *fileName, int count, CfgGroup *groups, int flag);

static __inline__ void SetVec4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

int LEVELCONFIG_Load__FP11LevelConfigPCc(LevelConfig *self, const char *fileName)
{
    CfgField *field;
    CfgGroup *group;

    field = &self->fields[0];
    *field = D_L01_002BAB10;
    field->data = &self->levelNumber;
    field = &self->fields[1];
    *field = D_L01_002BAB48;
    field->data = &self->multiplayer;
    field = &self->fields[2];
    *field = D_L01_002BAB78;
    field->data = &self->master;
    field = &self->fields[3];
    *field = D_L01_002BABB0;
    field->data = &self->gameplay;
    field = &self->fields[4];
    *field = D_L01_002BABE0;
    field->data = &self->sky;
    field = &self->fields[5];
    *field = D_L01_002BAC18;
    field->data = &self->segments;
    field = &self->fields[6];
    *field = D_L01_002BAC48;
    field->data = &self->zUp;
    field = &self->fields[7];
    *field = D_L01_002BAC80;
    field->data = &self->colGridCellDim;

    self->mobyAttrs[0] = D_L01_002BACB0;

    self->soundAttrs[0] = D_L01_002BACC8;
    self->soundAttrs[1] = D_L01_002BACE0;
    self->soundAttrs[2] = D_L01_002BACF8;
    self->soundAttrs[3] = D_L01_002BAD10;
    self->soundAttrs[4] = D_L01_002BAD28;
    self->soundAttrs[5] = D_L01_002BAD40;
    self->soundAttrs[6] = D_L01_002BAD58;
    self->soundAttrs[7] = D_L01_002BAD78;
    self->soundAttrs[8] = D_L01_002BAD98;

    field = &self->playerFields[0];
    *field = D_L01_002BADB8;
    field->data = &self->hitPoints;
    field = &self->playerFields[1];
    *field = D_L01_002BADF0;
    field->data = &self->ownedArmor;
    field = &self->playerFields[2];
    *field = D_L01_002BAE28;
    field->data = &self->equippedArmor;

    self->gadgetAttrs[0] = D_L01_002BAE58;
    self->gadgetAttrs[1] = D_L01_002BAE70;

    self->fileAttrs[0] = D_L01_002BAE90;

    group = &self->groups[0];
    *group = D_L01_002BAEA0;
    group->fields = self->fields;
    group = &self->groups[1];
    *group = D_L01_002BAED8;
    group->attrs = self->mobyAttrs;
    group = &self->groups[2];
    *group = D_L01_002BAF08;
    group->attrs = self->soundAttrs;
    group = &self->groups[3];
    *group = D_L01_002BAF40;
    group->fields = self->playerFields;
    group = &self->groups[4];
    *group = D_L01_002BAF78;
    group->attrs = self->gadgetAttrs;
    group = &self->groups[5];
    *group = D_L01_002BAFA8;
    group->attrs = self->fileAttrs;

    self->levelNumber = 1;
    self->multiplayer = 0;
    self->master = 0;
    self->gameplay = 0;
    self->sky = 0;
    self->segments = 0;
    self->zUp = 0;
    SetVec4(&self->colGridCellDim, 5.0f, 10.0f, 5.0f, 0.0f);
    self->hitPoints = 1;
    self->ownedArmor = 0;
    self->equippedArmor = 0;

    return CFG_LoadConfig__FPCciP8CfgGroupb(fileName, 6, self->groups, 1);
}

/* Registry of the object types. */

typedef struct {
    char name[20];
} DummyFormName;

/* A form of an object type. */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    MobyCollPrims *coll_prims;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 id;
    u32 unk_24[4];
} MobyForm;

typedef struct {
    MobyForm form;
    u8 unk_34[4];
} MobyFormSlot;

/* The loader finds the row of a type by its id and takes the names of the forms by index. */
typedef struct {
    u32 id;
    MobyTypeInfo *type_info;
    char *form_names[32];
} MobyTableEntry;

/* The description of a type of objects. The loader compares pvars_size with the size in the level file before it copies the handlers of the objects. */
typedef struct {
    char *name;
    void *init;
    void *term;
    void *update;
    void *damage;
    char *pvars_name;
    u32 pvars_size;
    u32 state_size;
    void *get_bounds;
    void *fix_links;
    void *moved;
    void *get_ground;
    void *init_type;
    RewardInfo *rewards;
    u32 reward_count;
    u32 flags;
    u32 unk_40;
    void *animation_event;
    void *update_type;
    void *animate_type;
    void *pre_draw_type;
    void *get_experience;
    void *reset_type;
    void *post_reset_type;
    void *get_effect_manager;
    void *get_extra_content_size;
} MobyTypeInfo;

/* A description and the zeros that align the object after it. */
typedef struct {
    MobyTypeInfo info;
    u32 unk_68[2];
} MobyTypeInfoSlot;

typedef struct {
    u32 unk_00;
    void *forms;
    u32 unk_08;
    void *mobys;
    MobyTypeInfo *info;
    void *init;
    void *term;
    void *update;
    void *damage;
    void *save;
    void *load;
    void *sync;
    u32 id;
    u32 unk_34[2];
    u32 moby_count;
    u32 unk_40[2];
    u8 form_count;
    u8 unk_49[2];
    u8 category;
    u16 unk_4C;
    u16 unk_4E;
} MobyTypeRecord;

typedef struct {
    s32 level;
    f32 bolts;
    f32 experience;
    s32 spawn_count;
} RewardInfo;

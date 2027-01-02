/* Engine, graphics and console libraries. */

/* Sizes and functions of a kind of actor. */
typedef struct {
    u32 first_actor;
    u32 actor_size;
    void *create_block;
    void *emit;
    void *update;
    void *post_update;
    void *animate;
    void *render;
    void *destroy;
    u32 unk_24;
} ACTOR_Type;

typedef struct {
    u16 first;
    u16 second;
} ActorReserve;

typedef struct {
    ActorReserve levels[33];
    u8 unk_84[4];
} ActorReserveTable;

typedef struct {
    s32 unk_00;
    s32 unk_04;
} ANIM_CursorPoolConfig;

typedef struct {
    void *get_radius;
    void *is_chasing;
} CollisionVTable;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} ColoredVertex;

/* Console settings that a development unit uses instead of its own. */
typedef struct {
    s16 time_zone;
    u8 screen_aspect;
    u8 unk_03;
    u8 language;
    u8 digital_audio;
    u8 summer_time;
    u8 unk_07;
} ConsoleSettings;

typedef struct {
    u8 corners[2];
} CubeEdge;

typedef struct {
    u8 unk_00[36];
    s32 bound;
} DiscCommandClient;

typedef struct {
    DiscCommandClient client;
    u8 unk_28[8];
} DiscNormalClientStorage;

typedef struct {
    s32 sector;
    s32 sectors;
    void *buffer;
    u8 mode[3];
    u8 unk_0F;
    void *interrupt_data;
    s32 *position;
    u8 unk_18[4072];
} DiscReadStorage;

/* The tag of a packet to the graphics interface. */
typedef struct {
    u64 tag;
    u64 registers;
} GifPacketTag;

/* One entry of the decoding tables of inflate. */
typedef struct {
    u8 operation;
    u8 bits;
    u16 value;
} InflateCode;

typedef struct {
    u32 animation;
    f32 speed;
    f32 unk_08;
    f32 unk_0C;
} LWANIM_StateInfo;

typedef struct {
    u32 block_size;
    u32 block_count;
    void *allocator;
    s32 wasted;
    char name[64];
} MemoryBucket;

typedef struct {
    s32 shape;
    f32 unk_04[4];
    Vec3 size;
    u8 unk_20[8];
} MobyCollPrim;

typedef struct {
    u8 count;
    MobyCollPrim *prims;
} MobyCollPrims;

/* The functions of one kind of navigation. */
typedef struct {
    void *functions[6];
} NavigateFunctions;

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 q;
} PacketColor;

typedef struct {
    s32 code;
    char *name;
} Ps2FileErrorName;

typedef struct {
    void *command;
    s32 unk_04;
} StreamerCommandSlot;

typedef struct {
    void *set_target;
    void *get_candidates;
    void *is_active;
} TEntryVTable;

typedef struct {
    TEntryVTable functions;
    u8 unk_0C[4];
} TEntryVTableSlot;

typedef struct {
    s8 x;
    s8 y;
} TexelOffset;

typedef struct {
    s32 usage;
    s32 format;
    u8 offset;
    u8 unk_09[3];
} VertexElement;

/* The formats stand in the order of the number of components. */
typedef struct {
    s32 type;
    s32 formats[4];
} VertexFormatRow;

typedef struct {
    VertexFormatRow rows[27];
    u32 unk_21C;
} VertexFormatTable;

typedef struct {
    s32 usage;
    char *name;
} VertexUsageName;

typedef struct {
    s32 file_usage;
    s32 usage;
} VertexUsageRow;

typedef struct {
    void *code;
    u32 base;
    u32 offset;
    s32 packet_size;
} Vu1MicroProgram;

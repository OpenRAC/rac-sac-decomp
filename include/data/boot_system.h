/* Data of the main program: memory, sound, movies, loading screens. */

typedef struct {
    s32 arena;
    s32 unk_04[9];
} AllocatorInfo;

/* Name and virtual table of a type that the compiler knows by itself. */
typedef struct {
    char *name;
    void *vtable;
} BuiltinTypeInfo;

typedef struct {
    s16 interlace;
    s16 output_mode;
    s16 field_mode;
    s16 unk_06;
    u32 unk_08[2];
} GraphicsParameters;

typedef struct {
    s32 slot;
    void *handler;
} KernelCallEntry;

typedef struct {
    u32 id;
    void *module;
    u32 check;
} LoadedModuleRecord;

typedef struct {
    u32 count;
    u32 count_check;
    LoadedModuleRecord records[1024];
} LoadedModuleRegistry;

/* Upload list of a vector unit program and its double buffer. */
typedef struct {
    void *upload;
    s32 base;
    s32 offset;
    s32 unk_0C;
} LoadingProgram;

/* A picture or color table of the loading screen with its graphics registers. */
typedef struct {
    s32 unk_00;
    s32 quadwords;
    s32 unk_08;
    s32 width;
    s32 height;
    u16 buffer_width;
    u16 unk_16;
    u8 format;
    u8 unk_19[7];
    u64 clamp;
    u64 tex0;
    u64 tex1;
    u64 alpha;
} LoadingTexture;

typedef struct {
    Matrix viewport;
    Matrix projection;
    f32 unk_80[51];
    u32 unk_14C;
} LoadingView;

typedef struct {
    char *texts[10];
    s8 unk_28[8];
} LocaleRecord;

typedef struct {
    u32 **results;
} RadResultList;

typedef struct {
    u32 *sizes;
} RadSizeList;

/* Settings of one channel for the reverb unit. */
typedef struct {
    s32 direct;
    s32 direct_high;
    s32 room;
    s32 room_high;
    s32 obstruction;
    f32 obstruction_low_ratio;
    s32 occlusion;
    f32 occlusion_low_ratio;
    f32 occlusion_room_ratio;
    f32 occlusion_direct_ratio;
    s32 exclusion;
    f32 exclusion_low_ratio;
    s32 outside_volume_high;
    f32 doppler;
    f32 rolloff;
    f32 room_rolloff;
    f32 air_absorption;
    u32 flags;
    void *connection;
    u8 unk_4C[4];
} ReverbChannelSettings;

/* Settings of the reverb unit in the order of the sound library. */
typedef struct {
    s32 instance;
    s32 environment;
    f32 size;
    f32 diffusion;
    s32 room;
    s32 room_high;
    s32 room_low;
    f32 decay_time;
    f32 decay_high_ratio;
    f32 decay_low_ratio;
    s32 reflections;
    f32 reflections_delay;
    f32 reflections_pan[3];
    s32 reverb;
    f32 reverb_delay;
    f32 reverb_pan[3];
    f32 echo_time;
    f32 echo_depth;
    f32 modulation_time;
    f32 modulation_depth;
    f32 air_absorption;
    f32 high_reference;
    f32 low_reference;
    f32 room_rolloff;
    f32 unk_70;
    f32 unk_74;
    u32 flags;
    u8 unk_7C[4];
} ReverbSettings;

/* Link of a circular list of the sound library. */
typedef struct {
    void *next;
    void *previous;
    void *data;
} SoundListNode;

/* Description of a sound file format: its name and the functions that serve it. */
typedef struct {
    char *name;
    u32 version;
    s32 unk_08;
    s32 unk_0C;
    void *open;
    void *close;
    void *read;
    s32 unk_1C;
    void *set_position;
    void *unk_24[3];
    SoundListNode node;
    s32 priority;
    s32 type;
    s32 size;
    s32 unk_48[10];
} SoundCodecDescription;

typedef struct {
    s32 header[4];
    s32 size;
    s32 type;
    s32 wait;
    s32 port;
    s32 data[16];
} SoundCommandPacket;

/* One command channel between the two processors with its service thread. */
typedef struct {
    SoundCommandPacket queue[128];
    SoundCommandPacket command;
    s32 reply[20];
    s32 thread_sema_settings[6];
    u8 unk_30C8[8];
    s32 reply_sema_settings[6];
    u8 unk_30E8[8];
    u8 stack[12288];
    void *handler;
    s32 command_id;
    u8 thread[296];
    u32 read_count;
    u32 write_count;
    s32 thread_sema;
    s32 reply_sema;
    u32 status;
    void *handler_argument;
    u8 unk_6238[8];
} SoundCommandPort;

/* A lock that one thread can take several times, with the parameters of its semaphore. */
typedef struct {
    s32 semaphore;
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attributes;
    u32 option;
    u32 owner;
    s32 depth;
} SoundLock;

/* A way to put out sound, with its functions. */
typedef struct {
    char *name;
    u32 version;
    s32 unk_08;
    void *calls_0C[2];
    s32 unk_14;
    s32 unk_18;
    void *calls_1C[3];
    u8 unk_28[24];
    s32 unk_40;
    s32 size;
    u8 unk_48[24];
    void *calls_60[6];
    u8 unk_78[36];
    void *call_9C;
    u8 unk_A0[4];
} SoundOutputDescription;

/* Hash of a sound name and the stream track that holds the sound. */
typedef struct {
    u32 name_hash;
    u32 track;
} SoundTrackEntry;

typedef struct {
    u64 overflows;
    s32 interrupt_id;
    s32 serial;
    s32 used;
    void *free_list;
    void *head;
    s32 current;
    u8 unk_20[8];
} TimerService;

typedef struct {
    u32 page_mask;
    u32 entry_high;
    u32 entry_low_even;
    u32 entry_low_odd;
} TlbEntry;

typedef struct {
    s32 kernel_count;
    s32 default_count;
    s32 extended_count;
    s32 wired;
    void *kernel_entries;
    void *default_entries;
    void *extended_entries;
} TlbInfo;

/* Positions and rotations of every key of the six paths of the ship. */
typedef struct {
    Vec3 positions_0[61];
    u8 unk_2DC[4];
    Vec4 rotations_0[61];
    Vec3 positions_1[75];
    u8 unk_A34[4];
    Vec4 rotations_1[75];
    Vec3 positions_2[61];
    u8 unk_11C4[4];
    Vec4 rotations_2[61];
    Vec3 positions_3[76];
    Vec4 rotations_3[76];
    Vec3 positions_4[61];
    u8 unk_20C4[4];
    Vec4 rotations_4[61];
    Vec3 positions_5[76];
    Vec4 rotations_5[76];
} TransitionPathKeys;

typedef struct {
    u32 pixel_bytes;
    u32 even_shift;
    u32 even_blocks;
    u32 odd_shift;
    u32 odd_blocks;
    u32 single_row;
    u32 edge_columns;
    u8 unk_1C[4];
} YuvBlitFormat;

typedef struct {
    u8 *dest;
    u8 *dest_next;
    u8 *luma;
    u8 *luma_next;
    u8 *cb;
    u8 *cr;
    u8 *alpha;
    u8 *alpha_next;
    s32 pitch;
    u8 *dest_start;
    u8 unk_28[24];
} YuvBlitState;

typedef struct {
    s32 shift;
    u8 unk_04[4];
} YuvChannelShift;

typedef struct {
    s32 **rows;
} YuvRowPointer;

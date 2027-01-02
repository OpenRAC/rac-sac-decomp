/* Pointers of the initialised data, by what they point to. */

typedef struct {
    u8 *bytes;
} ByteAddress;

typedef struct {
    void *callback;
} CallbackAddress;

typedef struct {
    void *address;
} DataAddress;

typedef struct {
    GENPAR_FireBaseConfig *config;
} FireBaseAddress;

typedef struct {
    f32 *values;
} FloatAddress;

/* The inputs of one difficulty: one byte for each input, the button below and the kind above. */
typedef struct {
    u8 *inputs;
} InputList;

typedef struct {
    s32 *values;
} IntegerAddress;

typedef struct {
    void *moby;
} MobyAddress;

typedef struct {
    void *type;
} MobyTypeAddress;

typedef struct {
    tPAUSEMENU_NODE *item;
} PauseMenuNodeAddress;

typedef struct {
    GENPAR_PlasmaWhipFireConfig *config;
} PlasmaWhipFireAddress;

/* One text of a table of texts. */
typedef struct {
    char *text;
} TextAddress;

/* Arena3DoorBridgeCtrl_RetractBridge__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts retracting the bridge and plays the bridge sound at its position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    int data[2];
} SOUND_ASSET_HANDLE;

/* The linked gate or bridge object: only its position is used here. */
typedef struct LinkedObject {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} LinkedObject;

typedef struct DoorBridgeParams {
    LinkedObject *gate;   /* 0x00 */
    LinkedObject *bridge; /* 0x04 */
} DoorBridgeParams;

typedef struct DoorBridgeVars {
    char pad_00[0x30];
    unsigned char gateState;   /* 0x30 */
    unsigned char bridgeState; /* 0x31 */
} DoorBridgeVars;

typedef struct Moby {
    char pad_00[0x54];
    DoorBridgeParams *params; /* 0x54 */
    DoorBridgeVars *vars;     /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L14_003D5868;
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void Arena3DoorBridgeCtrl_RetractBridge__FP4Moby(Moby *self)
{
    self->vars->bridgeState = 3;
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L14_003D5868, &self->params->bridge->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}

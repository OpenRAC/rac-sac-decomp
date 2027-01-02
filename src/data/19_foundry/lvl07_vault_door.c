/* Address of the first static midge that a vault door looks for. */
MobyAddress vault_door_static_midges[1] = {0}; /* D_L19_00278790 */

/* Address after the last static midge that a vault door looks for. */
MobyAddress vault_door_static_midges_end[1] = {0}; /* D_L19_00278794 */

/* Address of the first bolt thief that a vault door looks for. */
MobyAddress vault_door_bolt_thieves[1] = {0}; /* D_L19_00278798 */

/* Address after the last bolt thief that a vault door looks for. */
MobyAddress vault_door_bolt_thieves_end[1] = {0}; /* D_L19_0027879C */

/* Address of the first doppleganger that a vault door looks for. */
MobyAddress vault_door_dopplegangers[1] = {0}; /* D_L19_002787A0 */

/* Address after the last doppleganger that a vault door looks for. */
MobyAddress vault_door_dopplegangers_end[1] = {0}; /* D_L19_002787A4 */

/* Address of the first camera enemy that a vault door looks for. */
MobyAddress vault_door_cameras[1] = {0}; /* D_L19_002787A8 */

/* Address after the last camera enemy that a vault door looks for. */
MobyAddress vault_door_cameras_end[1] = {0}; /* D_L19_002787AC */

char lvl07_vault_door_pvars_name[24] = {
#include "data_inc/D_L19_002BB7E8.inc"
};

u32 lvl07_vault_door_sounds[2] = {
#include "data_inc/D_L19_002BB800.inc"
};

MobyTypeInfo Lvl07VaultDoor_typeInfo[1] = {
#include "data_inc/Lvl07VaultDoor_typeInfo.inc"
};

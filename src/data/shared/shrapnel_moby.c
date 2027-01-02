MobyTypeAddress shrapnel_moby_type[1] = {0}; /* D_L01_0026C7D0 */

u32 D_L01_0026C7D4[1] = {0}; /* D_L01_0026C7D4 */

/* Flight of the pieces of a broken object. */
LWSHRAPNEL_Config shrapnel_moby_first_config[1] = {
#include "data_inc/D_L01_0026C7D8.inc"
};

/* Flight of the pieces of a broken object. */
LWSHRAPNEL_Config shrapnel_moby_second_config[1] = {
#include "data_inc/D_L01_0026C858.inc"
};

/* Flight of pieces that are thrown with less speed. */
LWSHRAPNEL_Config shrapnel_moby_slow_config[1] = {
#include "data_inc/D_L01_0026C8D8.inc"
};

/* Flight of pieces that rise instead of falling. */
LWSHRAPNEL_Config shrapnel_moby_floating_config[1] = {
#include "data_inc/D_L01_0026C958.inc"
};

char shrapnel_moby_class_name[16] = {
#include "data_inc/D_L01_002A96E8.inc"
};

/* Pieces by form of the object; the first row is for all other forms. */
ShrapnelKind shrapnel_kinds[6] = {
#include "data_inc/D_L01_002ADC88.inc"
};

MobyTypeInfo ShrapnelMoby_typeInfo[1] = {
#include "data_inc/ShrapnelMoby_typeInfo.inc"
};

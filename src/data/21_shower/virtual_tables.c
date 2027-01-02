/* Censor bars in use. */
u32 censor_bar_count[1] = {0}; /* D_L21_0028F1D4 */

/* Material of the bar in the first of its two draw layers. */
u32 censor_bar_first_material[1] = {
#include "data_inc/D_L21_0028F1D8.inc"
};

/* Material of the bar in the second of its two draw layers. */
u32 censor_bar_second_material[1] = {
#include "data_inc/D_L21_0028F1DC.inc"
};

s32 soap_splash_dust_system[2] = {
#include "data_inc/D_L21_0028FB68.inc"
};

/* Foam between the bones of a soaped enemy. */
DUST_Config soap_splash_foam[1] = {
#include "data_inc/D_L21_002D02B8.inc"
};

ACTOR_Type soap_splash_actor_type[1] = {
#include "data_inc/D_L21_002D1318.inc"
};

VirtualEntry _vt$10SoapSplash[6] = {
#include "data_inc/_vt$10SoapSplash.inc"
};

VirtualEntry _vt$13CensorBarType[7] = {
#include "data_inc/_vt$13CensorBarType.inc"
};

VirtualEntry _vt$14SoapSplashType[7] = {
#include "data_inc/_vt$14SoapSplashType.inc"
};

VirtualEntry _vt$9CensorBar[6] = {
#include "data_inc/_vt$9CensorBar.inc"
};

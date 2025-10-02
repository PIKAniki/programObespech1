
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "MotorCtrl.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void FB_Motor(struct FB_Motor* inst)
{  
	inst->speed_integrator.in = (inst->u / inst->ke - inst->w) / inst->Tm;;
	inst->speed_integrator.dt = inst->dt;
	FB_Integrator(&inst->speed_integrator);
	inst->w = inst->speed_integrator.out;

	inst->position_integrator.in = inst->w;
	inst->position_integrator.dt = inst->dt;
	FB_Integrator(&inst->position_integrator);
	inst->phi = inst->position_integrator.out;
}

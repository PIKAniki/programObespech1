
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
void FB_Regulator(struct FB_Regulator* inst)
{
	REAL p_term = inst->e * inst->k_p;
	REAL i_term_input = inst->e * inst->k_i * inst->dt;
    
	i_term_input += inst->iyOld;
    
	inst->integrator.in = i_term_input;
	FB_Integrator(&inst->integrator);
    
	REAL unlimited_u = p_term + inst->integrator.out;
    
	if (unlimited_u > inst->max_abs_value) {
		inst->u = inst->max_abs_value;
	} else if (unlimited_u < inst->max_abs_value) {
		inst->u = -inst->max_abs_value;
	} else {
		inst->u = unlimited_u;
	}
    
	inst->iyOld = inst->u - unlimited_u;
    
}

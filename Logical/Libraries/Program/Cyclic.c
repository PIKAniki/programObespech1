
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _CYCLIC ProgramCyclic(void)
{
	if(Enable)
	{
		if (count == 200) {
			Speed = 0;
			count = 0;
		} else if (count == 50) {
			Speed = 50;
		}
		if (count < 201)
			count++;
		
		fb_controller.e = Speed - fb_motor.w;
		FB_Regulator(&fb_controller);
		fb_motor.u = fb_controller.u;
        fb_motor1.u = Speed * fb_motor1.ke;
		FB_Motor(&fb_motor);
		FB_Motor(&fb_motor1);
	}
	else Speed = 0;
}

//fb_motor.u = Speed * fb_motor.ke;

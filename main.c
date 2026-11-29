#include "stm32g431xx.h"
#include "generate3Phase.h"
#include "math.h"
#define PI 3.1416f


int main(){
	float theta = 0;

    PWMInit();

    while(1)
    {
        TIM1->CCR1 = (uint16_t)(200 + 199*sin(theta));

        theta += 0.02f;

        if(theta >= 2*PI)
        {
            theta = 0;
        }

        //for(volatile uint32_t i=0; i<3000; i++);
    }
}


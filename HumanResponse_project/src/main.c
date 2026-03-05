#include <platform.h>
#include <gpio.h>
#include <stdlib.h>
#include "leds.h"
#include "delay.h"

static int done;
int counter = 0;

void button_press_isr() {
	done = 1;
}

int main(void) {
	
	// Initialise LEDs.
	
	leds_init();
	
	// Enable Global Interrpts
	__enable_irq();
		
	// Set up on-board switch.
	gpio_set_mode(P_SW, PullUp);
	gpio_set_trigger(P_SW, Rising);
	gpio_set_callback(P_SW, button_press_isr);
	
	while (1) {
		
		leds_set(0, 0, 0);
		//counter = 0;
		done = 0;
		
		int rand_time = (rand() % (3000-1000+1)) + 1000;
		delay_ms(rand_time);
		
		leds_set(1,1,1);
		
		while (done == 0 && done != 1){
			counter ++;
			}
		leds_set(0,0,0);
		counter = 0;
		delay_ms(5000);
		}
			
	return 0;
	}

// *******************************ARM University Program Copyright � ARM Ltd 2016*************************************   

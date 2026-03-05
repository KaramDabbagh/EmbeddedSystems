//Zaid's code


#include <platform.h>
#include <gpio.h>
#include <stdlib.h>
#include <adc.h>
//#include "leds.h"
//#include "delay.h"

#define VREF (3.3)

volatile float calib[6];
volatile float voff[20];
volatile float von[20];
volatile float vdiff[20];
volatile float vdiffsum;
volatile float avgdif;
volatile float vbat;
volatile float upper = 2.85;
volatile float lower = 2;
volatile float diff;
volatile int res;
volatile int i;




//
void init(){
	gpio_set_mode(P_LED_R, Output);
	gpio_set_mode(P_LED_G, Output);
	gpio_set_mode(P_LED_B, Output);
	gpio_set_mode(P_IR, Output);
}

void leds_set(int R, int G, int B){
	gpio_set(P_LED_R, R);
	gpio_set(P_LED_G, G);
	gpio_set(P_LED_B, B);
}

void delay_ms(volatile int count) {
	count*=10;
  while (count--) {
        // Do nothing, just waste time
  }
}
//
void calibration(){
	diff = upper - lower;
	for(i = 0; i < 6; i++){
		calib[i] = lower + 0.2 * i * diff;
	}
}

float measure_ir(){
	for(i = 0; i < 20; i++){
		res = (int)adc_read(P_ADC);
		voff[i] = (float)res * VREF / ADC_MASK;
		delay_ms(20);
	}
	delay_ms(10000);
	vdiffsum = 0;
	for(i = 0; i < 20; i++){
		res = (int)adc_read(P_ADC);
		von[i] = (float)res * VREF / ADC_MASK;
		vdiff[i] = voff[i] - von[i];
		vdiffsum += vdiff[i];
		delay_ms(20);
	}
	vdiffsum /= 20;
	return vdiffsum;
}

void pick_leds(){
	res = (int)adc_read(P_ADC);
	vbat = (float)res * VREF / ADC_MASK;
	// Unstable calibration
	if(vbat >= calib[0] && vbat < calib[1]) leds_set(1, 1, 1); 
	else if(vbat >= calib[1] && vbat < calib[2]) leds_set(1, 0, 1);
	else if(vbat >= calib[2] && vbat < calib[3]) leds_set(1, 0, 0);
	else if(vbat >= calib[3] && vbat < calib[4]) leds_set(0, 1, 1);
	else if(vbat >= calib[4] && vbat < calib[5]) leds_set(0, 0, 1);
	else if(vbat >= calib[5]) leds_set(0, 1, 0);
	else leds_set(0, 0, 0);
}

int main(void){
	adc_init(P_ADC);
	init();
	calibration();
	avgdif = measure_ir();
	float read_value = 0;
	while(1){
		pick_leds();
		delay_ms(20);
		read_value = adc_read(P_ADC);
	}
}

// *******************************ARM University Program Copyright © ARM Ltd 2016*************************************   

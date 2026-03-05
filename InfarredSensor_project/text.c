#include <platform.h>
#include <adc.h>
#include <gpio.h>

#define LED_OUTPUT PB_7
#define IR_LED_CONTROL PA_8 //  IR LED
#define ADC_INPUT PA_0 //  ADC input

#define RESISTOR_1 (150)
#define RESISTOR_2 (15000)
#define SCALING_FACTOR ((RESISTOR_1 + RESISTOR_2) / RESISTOR_2)
#define REFERENCE_VOLTAGE (3.3)
#define SAMPLE_COUNT 25 

volatile float avg_readings;
volatile float ambient_value;
volatile float ir_value;
volatile float the_diff;

float read_adc_value() {
    volatile int adc_data = adc_read(ADC_INPUT);
    return (float)adc_data * SCALING_FACTOR * REFERENCE_VOLTAGE / ADC_MASK;
}

float get_average_adc_value() {
    float total = 0.0;
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        total += read_adc_value();
    }
		
    avg_readings = total / SAMPLE_COUNT;
    return avg_readings;
}



//---------------------------------------------------------------------------------------
//  measure light levels and calculate difference


float measure_light_difference() {
	

        gpio_set(IR_LED_CONTROL, 0); // IR LED off
        ambient_value = get_average_adc_value();

        // Measure IR reflected light
        gpio_set(IR_LED_CONTROL, 1); // IR LED on
        ir_value = get_average_adc_value();

	 the_diff = ir_value - ambient_value;
        // Calculate the difference
      return  the_diff ;
}
//-----------------------------------------------------------------------------

// Function to update LEDs based on light difference


void update_leds(float light_diff) {
        if (the_diff < 0.15) {  
            gpio_set(LED_OUTPUT, 0); // no object
        } else {
            gpio_set(LED_OUTPUT, 1); // Object exists
        }
    }


int main(void) {

    gpio_set_mode(LED_OUTPUT, Output);
    gpio_set_mode(IR_LED_CONTROL, Output);
    adc_init(ADC_INPUT);
		
	while (1) {
        float light_difference = measure_light_difference(); //light_difference = ir_value(on) - ambient_value(off)
        update_leds(light_difference);
    }


}
#define F_CPU 1000000

#define D4 eS_PORTD4
#define D5 eS_PORTD5
#define D6 eS_PORTD6
#define D7 eS_PORTD7
#define RS eS_PORTD0
#define EN eS_PORTD1

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h" // Include your LCD library header file

// Define the reference voltage (Vref) for ADC
#define VREF 2.56
char buffer[50];

// Function to initialize ADC
void ADC_Init() {
	// Set reference voltage to internal 2.56V
	ADMUX = (1 << REFS1) | (1 << REFS0);
	// Enable ADC and set prescaler to 128 (for better accuracy)
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

// Function to read ADC value from LM35
uint16_t Read_ADC(uint8_t channel) {
	// Select ADC channel
	ADMUX = (ADMUX & 0xF8) | (channel & 0x07);
	// Start conversion
	ADCSRA |= (1 << ADSC);
	// Wait for conversion to complete
	while (ADCSRA & (1 << ADSC));
	// Return ADC value
	return ADC;
}

volatile uint8_t pinC0High = 0;
uint8_t Fan = 0;

ISR(INT0_vect) {
	pinC0High = 1;
}

ISR(INT1_vect) {
	pinC0High = 2;
}


int main() {

	pinC0High = 0;	
	DDRD |= 0b11110011;
	DDRB |= 0x01;
	// Initialize ADC
	ADC_Init();

	// Initialize LCD (use your library functions)
	Lcd4_Init(); // Example: Initialize your LCD
	
	GICR |= (1 << INT0);
	GICR |= (1 << INT1); // Enable INT0 interrupt
	
	MCUCR |= (1 << ISC01);
	MCUCR &= ~(1 << ISC00); // Falling edge triggers interrupt
	MCUCR |= (1 << ISC11);
	MCUCR &= ~(1 << ISC10); // Falling edge triggers interrupt
	
	sei();
	
	while (1) {
		// Read LM35 output (connected to ADC channel 0)
		uint16_t adc_value;

		if(pinC0High == 0){
		adc_value = Read_ADC(0);

		//Convert ADC value to temperature (in Celsius)
		float voltage = (adc_value * VREF) / 1024.0;
		int temperature = floor(voltage*100);
		
		Lcd4_Clear();
		Lcd4_Set_Cursor(1,3);
		sprintf(buffer, "Temp : %d C",temperature); // Display label
		Lcd4_Write_String(buffer);
		if(Fan == 0 && temperature > 31)
		{
			Fan = 1;
			PORTB = 0x01;
		}
		if(Fan == 1 && temperature < 31)
		{
			Fan = 0;
			PORTB = 0x00;
		}
		// Delay for stability
		_delay_ms(1000);
		
		}
		
		else if(pinC0High == 1){
			Lcd4_Clear();
			Lcd4_Set_Cursor(1,1);
			Lcd4_Write_String("FIRE DETECTED!");
			
			// Wait for a short duration to debounce the input
			_delay_ms(1000);
			// Reset the flag
			pinC0High = 0;
			
		}
		else if(pinC0High == 2)
		{
			Lcd4_Clear();
		    Lcd4_Set_Cursor(1,2);
			Lcd4_Write_String("INTRUDER!");
			
			// Wait for a short duration to debounce the input
			_delay_ms(1000);
			// Reset the flag
			pinC0High = 0;
		}
	}
	
	return 0;
}

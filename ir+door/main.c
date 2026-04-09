#define F_CPU 1000000
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

volatile uint16_t choice = 0;

ISR(INT2_vect){
	choice = 1; 
}

int main() {
	DDRB = 0x01;
	int c = 2;
	while (c--) {	
		PORTB = 0x01;
		_delay_ms(1);
		PORTB = 0x00;
		
		_delay_ms(300);
		
		PORTB = 0x01;
		_delay_ms(2);
		PORTB = 0x00;
		_delay_ms(1000);
	}
	
	GICR |= (1 << INT2);
	MCUCSR &= ~(1 << ISC2);
	sei();
	
	while(1)
	{
		
		if(choice == 1){
			PORTB = 0x01;
			_delay_ms(1);
			PORTB = 0x00;
			
			_delay_ms(300);
			
			PORTB = 0x01;
			_delay_ms(2);
			PORTB = 0x00;
			_delay_ms(1000);
			choice = 0;
		}
	} 
	
	
	return 0;
}

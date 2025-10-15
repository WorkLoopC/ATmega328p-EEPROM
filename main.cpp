#include <avr/eeprom.h>
#include <avr/io.h>
#include <util/delay.h>

#define LED_PIN PB0
#define BUTTON_PIN PD2
#define EEPROM_ADDRESS 0x00

uint8_t read_mode()
{
    uint8_t mode = eeprom_read_byte((uint8_t *)EEPROM_ADDRESS);
    return mode;
}

void save_mode(uint8_t mode)
{
    eeprom_update_byte((uint8_t *)EEPROM_ADDRESS, mode);
}

int main(void)
{
    DDRB |= (1 << LED_PIN);
    uint8_t mode = read_mode();
    PORTD |= (1 << BUTTON_PIN);

    while (1)
    {
        if (!(PIND & (1 << BUTTON_PIN)))
        {
            _delay_ms(20);                   // Debounce
            if (!(PIND & (1 << BUTTON_PIN))) // Double check protoze pri napajeni MCU pravdepodobne trva nez se nastavi
                                             // pull-up rezistor a mode se pri zapnuti zvysi o 1
            {
                mode++;
                if (mode > 3)
                    mode = 0;
                save_mode(mode);
                while (!(PIND & (1 << BUTTON_PIN)))
                    ;
                _delay_ms(20);
            }
        }

        switch (mode)
        {
        case 0:
            PORTB &= ~(1 << LED_PIN);
            break;
        case 1:
            PORTB |= (1 << LED_PIN);
            _delay_ms(200);
            PORTB &= ~(1 << LED_PIN);
            _delay_ms(200);
            break;
        case 2:
            PORTB |= (1 << LED_PIN);
            _delay_ms(100);
            PORTB &= ~(1 << LED_PIN);
            _delay_ms(100);
            break;
        case 3:
            PORTB |= (1 << LED_PIN);
            break;
        }
    }
}

#include <reg51.h>

#define SEG P3      // Segment data port
#define DIG P2      // Digit control port

// Common Cathode 7-segment codes for 0-9
unsigned char code seg_code[10] = {0x3F,0x06,0x5B,0x4F,
                                   0x66,0x6D,0x7D,0x07,
                                   0x7F,0x6F};

void delay_ms(unsigned int ms);
void display_number(unsigned int num);

void main(void)
{
    unsigned int count;

    while(1)
    {
        for(count = 9999; count > 0; count--) // Countdown
        {
            unsigned int i;
            for(i = 0; i < 100; i++) // Maintain display refresh
                display_number(count);
        }
    }
}

void display_number(unsigned int num)
{
    unsigned char d1, d2, d3, d4;

    d1 = num / 1000;          // Thousands
    d2 = (num / 100) % 10;    // Hundreds
    d3 = (num / 10) % 10;     // Tens
    d4 = num % 10;            // Ones

    // Turn off all digits first (optional but safe)
    DIG = 0x00;

    // Digit 1 (P2.0) — active HIGH with BC547 low-side driver
    DIG = 0x01;               // 0000 0001 – enable D1
    SEG = seg_code[d1];
    delay_ms(2);
    DIG = 0x00;               // disable

    // Digit 2 (P2.1)
    DIG = 0x02;               // 0000 0010 – enable D2
    SEG = seg_code[d2];
    delay_ms(2);
    DIG = 0x00;

    // Digit 3 (P2.2)
    DIG = 0x04;               // 0000 0100 – enable D3
    SEG = seg_code[d3];
    delay_ms(2);
    DIG = 0x00;

    // Digit 4 (P2.3)
    DIG = 0x08;               // 0000 1000 – enable D4
    SEG = seg_code[d4];
    delay_ms(2);
    DIG = 0x00;
}


void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 127; j++);
}

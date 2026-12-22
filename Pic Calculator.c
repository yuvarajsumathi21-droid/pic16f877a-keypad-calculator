// PIC16F877A Configuration Bit Settings
// 'C' source line config statements
// CONFIG
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.



#include <xc.h>
#define _XTAL_FREQ 20000000
#define Rs RC0
#define Rw RC1
#define En RC2
#define R4 RB0
#define R3 RB1
#define R2 RB2
#define R1 RB3
#define C1 RB4
#define C2 RB5
#define C3 RB6
#define C4 RB7    

void lcd_cmd(char a)
{
    PORTD=a;
    Rs=0;
    Rw=0;
    En=1;
    __delay_ms(100);
    En=0;
}
void data(char b)
{
    PORTD=b;
    Rs=1;
    Rw=0;
    En=1;
     __delay_ms(100  );
    En=0;
}
void string(char *str)
{
	while(*str)
	{
		data(*str);
		str++;
	}
}
char keypad()
{
   
    
    
        R1=R2=R3=R4=0;
        R1=1;R2=R3=R4=0;
        if(C1==1)
        {
            while(C1==1);
                return' ';
        }
        if(C2==1)
        {
            while(C2==1);
               return'0';
        }
        if(C3==1)
        {
            while(C3==1);
            return'=';
        }
        if(C4==1)
        {
            while(C4==1);
           return'+';
        }
        R2=1;R1=R3=R4=0;
        if(C1==1)
        {
            while(C1==1);
            return'1';
        }
        if(C2==1)
        {
            while(C2==1);
            return'2';
        } 
        if(C3==1)
        {
            while(C3==1);
         return'3';
        }
        if(C4==1)
        {
            while(C4==1);
           return'-';
        }
         R3=1;R1=R2=R4=0;
        if(C1==1)
        {
            while(C1==1);
          return'4';
        }
        if(C2==1)
        {
            while(C2==1);
            return'5';
        }
        if(C3==1)
        {
            while(C3==1);
           return'6';
        }
        if(C4==1)
        {
            while(C4==1);
            return'*';
        }
         R4=1;R1=R2=R3=0;
        if(C1==1)
        {
            while(C1==1);
            return'7';
        }
        if(C2==1)
        {
            while(C2==1);
            return'8';
        }
        if(C3==1)
        {
            while(C3==1);
            return'9';
        }
        if(C4==1)
        {
            while(C4==1);
           return'/';
        }
         return 0;
    
    
}
void main()
{
    char key; char op; int result=0,num1=0,num2=0;
	TRISD=0x00;
    TRISC=0x00;
    TRISB=0Xf0;
   
    lcd_cmd(0x38);
	lcd_cmd(0x0c);
	lcd_cmd(0x06);
	lcd_cmd(0x01);
	lcd_cmd(0x80);
	
	string("Enter");
	while(1)
	{
	key=keypad();
	if(key==0)
	continue;
	//first number
	while((key=keypad())==0);
	if(key>='0'&&key<='9')
	{
	num1=(key-'0');
	data(key);
}
	while((key=keypad())==0);
if(key>='0'&&key<='9')
	{
	num1=num1*10+(key-'0');
	data(key);
}
	
//operator
while((key=keypad())==0);
if(key=='+'||key=='-'||key=='*'||key=='/')
{
op=key;
}
data(key);
//Second number
while((key=keypad())==0);
if(key>='0'&&key<='9')
{
num2=(key-'0');
data(key);
}
while((key=keypad())==0);
if(key>='0'&&key<='9')
{
num2=num2*10+(key-'0');
data(key);
}
//Equal
while((key=keypad())==0);
if(key=='=')
{
switch(op)
{
case'+':
	result = num1+num2;
break;
case'-':
	result = num1-num2;
break;
case'*':
	result = num1*num2;
break;
case'/':
	result = num1/num2;
break;
}


if(result>10)
{
	 lcd_cmd(0xc0);
	data((result/10)+'0');
	data((result%10)+'0');
}
else
{
	 lcd_cmd(0xc0);
	data(result+'0');
}
}
	}
}
	

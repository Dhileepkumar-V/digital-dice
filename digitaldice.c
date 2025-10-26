//digital dice 
#include<lpc21xx.h>
#define pins  0xff
#define rs 1<<8
#define enable  1<<9

void initial(void);
void data(unsigned char);
void string(unsigned char *st);
void timer(void);
void cmd (unsigned char cmd1);
void task(void) __irq;

void delay(int ms)
{
	int i;
	for(;ms>0;ms--)
	 for(i=12000;i>0;i--);
 }


int main()
{  
	 
	
   initial();
   string("Digital dice");
	 timer();
	 PINSEL1=0X01;
	 VICIntSelect=0x00;
	 VICVectCntl0=(0X20)|14;
	 VICVectAddr0=(unsigned long)task;
	 EXTMODE=0X00;
	 EXTPOLAR=0X00;
	 VICIntEnable=1<<14;
	while(1)
	{ 
  }
	
}
void initial()
{
 IODIR0=pins|rs|enable;
	cmd(0x01);
	cmd(0x02);
	cmd(0x0C);
	cmd(0x80);
	cmd(0x38);
}

void cmd(unsigned char cmd1)
{
 IOCLR0=pins;
 IOSET0=cmd1;
 IOCLR0=rs;
 IOSET0=enable;
 delay(2);
 IOCLR0=enable;
}
void data(unsigned char A)
{ 
IOCLR0=pins;
IOSET0=A;
IOSET0=rs;
IOSET0=enable;
	delay(2);
IOCLR0=enable;

}

void string(unsigned char*st)
{
   while(*st)
	 {
     data(*st++);
   }
}

void timer(void)
{
 T0PR=6;
	T0TCR=0X01;
}
char count='1';
	

void task(void) __irq
{  
	int s;
  EXTINT=0x01;
	T0TCR=0X00;
	 s=T0PC;
  cmd(0xc0);
  data((char)s+48);
  cmd(0xcf);
  data(count++);
  T0TCR=0x01;
  VICVectAddr=0;
	
}
#include "fileh.h"
#define timerI 0x1c
#define com4I 0x74
int itemp_cnt,iflag,ix,iy;
unsigned char ibuf;
unsigned char itemp[100];

void interrupt new_proc_timerI( ... );        //中斷副程式
void interrupt new_proc_com4I( ... );         //觸控面板副程式(沒用)
int timer_cnt,com4_cnt;
  void interrupt (*old_proc_timerI)( ... );
  void interrupt (*old_proc_com4I)( ... );
void main()
{
  unsigned char aa,bb,cc,buf[10];
  int i,x,y;
//  void interrupt (*old_proc_timerI)( ... );
//  void interrupt (*old_proc_com4I)( ... );
  old_proc_timerI=getvect(timerI);         //儲存舊有timerI中斷值
  old_proc_com4I=getvect(com4I);           //儲存舊有com4I中斷值

  disable();                           //disable任何輸出的中斷值
  setvect(timerI,new_proc_timerI);     //呼叫中斷副程式
  setvect(com4I,new_proc_com4I);       //呼叫觸控面板副程式
  outportb(0x021,0x00);                //interrupt enable reg
  enable();                            //enable任何輸出的中斷值
  while(1)
  {
    delay(10);
    if(iflag)
    {
//      printf("  %d     %d    \n ",itemp[itemp_cnt],itemp_cnt);
      if(iflag==2)
	printf("  %d     %d    free  \n ",ix,iy);
      else
	printf("  %d     %d          \n ",ix,iy);

      iflag=0;

    }
/*
    aa=inportb(0x64);
    {

      if(aa==29)
      {
	aa=inportb(0x60);
	if(aa==1)
	  break;
	if(aa==2)
	 clrscr();
      }
      if(aa&0x20)
      {
	aa=inportb(0x60);
	for(i=0;i<4;i++) buf[i]=buf[i+1];
	buf[4]=aa;
	if(buf[0]==64 || buf[0]==65)
	{
	  if(buf[1]<4 && buf[3]<4 )
	  {
	    x=buf[1]*256+buf[2];
	    y=768-(buf[3]*256+buf[4])*768.0/1024.0;
	    printf(" \n %d, %d " ,x,y);
	    printf("\n %d ,%d ,%d ,%d ,%d ,",buf[0],buf[1],buf[2],buf[3],buf[4]);
	  }
	}
      }



    }
*/
  }
  disable();
  setvect(timerI,old_proc_timerI);
  setvect(com4I,old_proc_com4I);
  enable();
}


void interrupt new_proc_timerI( ... )
{
  timer_cnt++;
}

void interrupt new_proc_com4I( ... )
{
  ibuf=inportb(0x64);
  if(ibuf&0x20)
  {
    for(ibuf=0;ibuf<4;ibuf++)
      itemp[ibuf]=itemp[ibuf+1];
    itemp[4]=inportb(0x60);
    if(itemp[0]==64 || itemp[0]==65)
    {
      if(itemp[1]<4 && itemp[3]<4 )
      {
	    ix=itemp[1]*256+itemp[2];
	    iy=768-(itemp[3]*256+itemp[4])*768.0/1024.0;
	    if(itemp[0]==64)
	      iflag=1;
	    else
	      iflag=2;

      }
    }
  }
//  printf("q ");
  old_proc_com4I();
}

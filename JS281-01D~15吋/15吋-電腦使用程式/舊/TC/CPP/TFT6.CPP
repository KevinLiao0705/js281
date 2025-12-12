#include"headw.h"
#include"testw.h"


#define GOFF_F 0
#define GOFF_B 14
#define GON_F  0
#define GON_B  1



#define YOFF_F 0 //0
#define YOFF_B 14 //6
#define YON_F  0 //9
#define YON_B  1  //14


#define ROFF_F 0 //0
#define ROFF_B 14//4
#define RON_F  0 //1
#define RON_B  1  //13

//#define GOFF_F 0
//#define GOFF_B 2
//#define GON_F  0
//#define GON_B  10


//#define YOFF_F 0
//#define YOFF_B 6
//#define YON_F  0
//#define YON_B  14


//#define ROFF_F 0
//#define ROFF_B 4
//#define RON_F  0
//#define RON_B  13



typedef struct
{
  int flag;
  int off_f,off_b,on_f,on_b;
  char onstr[15];
  char offstr[15];
}ICON;


char err_str[21][30]=
{
  " 1: +5V LVPS",
  " 2: PEAK CATHODE CURRENT ",
  " 3: WIDE PULSE WIDTH",
  " 4: AVE BODT CURRENT",
  " 5: LOW BIPS VOLTAGE",
  " 6: HVPS HIGH",
  " 7: HVPS OVER CURRENT",
  " 8: +25V LVPS",
  " 9: -15V LVPS",
  "10: PEAK BODY CURRENT",
  "11: WINDOW ARC",
  "12: A",
  "13: HIGH REF POWER",
  "14: VAC-ION CURRENT",
  "15: +15V LVPS",
  "16: HVPS LOW",
  "    TIMER U22",
  "    TIMER U23",
  "    TIMER U25",
  "    TIMER U24",
  "    TIMER U27",
};




void dispicon(int x,int y,ICON icon);
void disp_io();
void rs232();
void transfer_out();
void transfer_in();
void disp_timer();
void disp_errstr();
void disp_errset(int set);
void disp_errval();
void out_data();
char *input_bar(char *fstr,int xx,int yy);


  ICON in_icon[66]={
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT1"," EXT INT1"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," NOT FLT "," NOT FLT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," GR PS2  "," GR PS2  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PS "," +25V PS "},
  { 1,ROFF_F,ROFF_B,RON_F,RON_B," PLS INH "," PLS INH "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REM RST "," REM RET "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REMOTE  "," REMOTE  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," HV OFF  "," HV OFF  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR ON  "," PWR ON  "}, //

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR1 RDY"," BVR1 RDY"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PS "," +15V PS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  +5V PS ","  +5V PS "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS ON  "," PLS ON  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR OFF "," PWR OFF "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BSC EN  "," BSC EN  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  ","  RAD ON "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR2 RDY"," BVR2 RDY"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," GR PS1  "," GR PS1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," -15V PS "," -15V PS "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV INH  "," HV INH  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," LOC REST"," LOC REST"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS OFF "," PLS OFF "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  HV ON  ","  HV ON  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CB RDY  "," CB RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS2 "," ION PS2 "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," C/M DI  "," C/M DI  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR AF  "," BVR AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CAB AF  "," CAB AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL WF  "," SOL WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT2 WF "," TWT2 WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVPS AT "," HVPS AT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   WT    ","   WT    "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV LOW  "," HV LOW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL PS1 "," SOL PS1 "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," BIAS 1  "," BIAS 1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SPARE DI"," SPARE DI"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT DI  "," TWT DI  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 AF "," TWT1 AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  MW WF  ","  MW WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV1 WF  "," HV1 WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT AT  "," TWT AT  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  HV HI  "," HV HI   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I1  "," ION I1  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL PS2 "," SOL PS2 "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," BIAS 2  "," BIAS 2  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS1 "," ION PS1 "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SIDE DI "," SIDE DI "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT2 AF "," TWT2 AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV SW  ","  HV SW  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV2 WF  "," HV2 WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 WF "," TWT1 WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," INV AT  "," INV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," WG PRES "," WG PRES "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I2  "," ION I2  "},
  };

  ICON out_icon[24]={
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," SUB SYS "," SUB SYS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," DR INT  "," DR INT  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  ION I  ","  ION I  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA LOAD "," KA LOAD "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," F/L EN  "," F/L EN  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOCAL  "," LOCAL   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS ON  "," PLS ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV RDY  "," HV RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," LVPS EN "," LVPS EN "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"F/S SL EN","F/S SL EN"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," COOLING "," COOLING "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," ANT SW  "," ANT SW  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," NOT RST "," NOT RST "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  FAULT  ","  FAULT  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS EN  "," PLS EN  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  HV ON  ","  HV ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR ON  "," PWR ON  "},
  };

union TEMP
   {
     unsigned char a[2];
     unsigned int i;
   };

int intf[72]=
   {
      11,22,33,10,21,32, 9,19,
      30, 8,31,20, 7,18,23,27,
       4,15,26, 3,14,13,24, 1,
      12,44,55,66,65,42,53,64,
      41,52,63,40,51,62,39,50,
      61,38,49,60,37,48,59,36,
      47,58,35,34,45,56, 0, 0,
      29, 6,43,54,46,57,16,28,
      17, 5,25, 2, 0, 0, 0, 0
    } ;

int outtf[24]=
    {
      24,23,22,10,15,12,16,13,
       9, 5,19, 8,21, 3, 2,11,
      18, 1, 7,17,20, 4,14, 6
    } ;

char bit_trans[8]={1,2,4,8,16,32,64,128};




int rxmod=100,rxmod_buf=100,rxcnt,debug=0;
int errval[40];
int errdn[100];
//int errup[20];
//int timset[5];
unsigned char mod0_buf[100],mod1_buf[100],mod2_buf[100];
unsigned int chksum;
int errset=0,setf=0;
TEMP temp;

void main()
{
  union KB key;
  char *s,rs232_buf,temp,temp1;
  int x,y,a,i,rs232_back;
  char str[20];
  int debug1;
  float buf;
  _background_attrib(0);
  _cursor(15,0);
  union REGS inreg;
  union REGS outreg;
  inreg.h.ah=0x0b;
  inreg.h.bh=1;
  inreg.h.bl=0;
  int86(0x10,&inreg,&outreg);

/*
  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=208;
  inreg.h.bl=2;                   //gb
  int86(0x10,&inreg,&outreg);

  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=210;
  inreg.h.bl=10;                 //gf
  int86(0x10,&inreg,&outreg);

  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=48;
  inreg.h.bl=6;                   //yb
  int86(0x10,&inreg,&outreg);

  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=54;
  inreg.h.bl=14;                 //yf
  int86(0x10,&inreg,&outreg);

  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=96;
  inreg.h.bl=4;                  //rb
  int86(0x10,&inreg,&outreg);

  inreg.h.ah=0x10;
  inreg.h.al=0x00;
  inreg.h.bh=164;
  inreg.h.bl=13;                //rf
  int86(0x10,&inreg,&outreg);
*/
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke(' ',x,y,0,0,0,0);

//  input_bar("test",10,2);
//  bioscom(0,0x03|0x00|0x00|0xe0,1);
//  outportb(0x2fb,0x80);
//  outportb(0x2f8,0x30);
//  outportb(0x2f9,0x00);
//  outportb(0x2fb,0x03);
//  outportb(0x2fc,0x03);
//  outportb(0x2f9,0x00);
  outportb(0x3fb,0x80);
  outportb(0x3f8,12);
  outportb(0x3f9,0);
  outportb(0X3fb,0x0b);  //8.n.1
  outportb(0X3fc,0x02);
  outportb(0X3f9,0x00);

  while(1)
  {
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    while(!bioskey(1))
    {
      rs232();
      if(rxmod_buf==0)
	disp_io();
      if(rxmod_buf==1)
	disp_errval();
//      disp_timer();
//      debug1++;
//      itoa(debug1,str,10);
//      _spoke1(str,20,2,15,0);
    }
    key.i=bioskey(0);
    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case CR:
	  if(setf==0)
	    break;
	  if(errset==0)
	    break;
	  if(errset<=32)
	  {

	    buf=float(errdn[errset-1]);
	    buf=buf-2048.0;
	    buf=buf/2048.0*10.0 ;
	    sprintf(str,"%3.1f",buf);
	    buf=atof(input_bar(str,20,24));
	    errdn[errset-1]=int(buf*2048.0/10.0+2048.0);
	    disp_errset(errset);
	  }
	  if(errset>32)
	  {
	    sprintf(str,"%d",errdn[errset-1+8]);
	    errdn[errset-1+8]=atoi(input_bar(str,20,24));
	    disp_errset(errset);
	  }
	    break;


	case ESC:
	  goto quit;
	case TAB:
	  if (setf==0)
	    break;
	  errset++;
	  if (errset>37)
	    errset=0;
	  disp_errset(errset);
	  break;
	case '1':
	  break  ;
	case '2':
	  break  ;
	case '3':
	  break  ;
	case '4':
	  break;
	case '5':
	  break;
	case '6':
	  break;
	case '7':
	  break;
	case '8':
	  break;
	case '9':
	  break;
	case '0':
	  break  ;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case INS:
	  break;
	case HOME:
	  break;
	case END :
	  break;
	case PGUP :
	  break;
	case PGDN :
	  break;
	case RIGHT:
	  break;
	case LEFT:
	  break;
	case UP:
	  break;
	case DOWN:
	  break;
	case F1:
	  outportb(0x3f8,0x38);
	  errset=0;
	  break;
	case F2:
	  outportb(0x3f8,0x49);
	  errset=0;
	  break;
	case F9:
	  out_data();
	  errset=0;
	  break;
      }
    }
  }

quit:
_background_attrib(BK_BLINK);
for(y=1;y<=25;y++)
 for(x=1;x<=80;x++)
  _cpoke1(' ',x,y,7,0);
_cursor(15,15);
}

void dispicon(int x,int y,ICON icon)
{
  if(icon.flag==0)
    _spoke1(icon.offstr,x,y,icon.off_f,icon.off_b);
  else
    _spoke1(icon.onstr,x,y,icon.on_f,icon.on_b);
}
void disp_io()
{
  static int i=0;
  int x,y;
  if(i<66)
  {
    x=i/11;
    y=i%11;
    x=x*10+1;
    y=y*2+4;
    dispicon(x,y,in_icon[i]);
  }
  else
  {
    x=(i-66)/12;
    y=(i-66)%12;
    x=x*10+61;
    y=y*2+2;
    dispicon(x,y,out_icon[i-66]);
  }
  i++;
  if(i>=90)
    i=0;
}

void out_data()
{
  int i;
  int sum=0;
  TEMP temp1;
  outportb(0x3f8,0x78);
  delay(20);
  for(i=0;i<45;i++)
  {
    temp1.i=errdn[i];
    outportb(0x3f8,temp1.a[0]);
    sum+=temp1.a[0];
    delay(5);
    outportb(0x3f8,temp1.a[1]);
    sum+=temp1.a[1];
    delay(5);
  }
    temp1.i=sum;
    outportb(0x3f8,temp1.a[0]);
    delay(5);
    outportb(0x3f8,temp1.a[1]);
    delay(5);
}

void rs232()
{
  int i;
  char str[20];
  unsigned char status,rxdata;
    status=inportb(0x3fd);
    if(status&0x01)
    {
      rxdata=inportb(0x3f8);
      if(status&0x04)
      {
	if(rxdata==0x38)
	{
	  rxmod=0;
	  rxcnt=0;
	}
	else if(rxdata==0x49)
	{
	  rxmod=1;
	  rxcnt=0;
	}
	else if(rxdata==0x97)
	{
	  rxmod=2;
	  rxcnt=0;
	}
	else
	{
	  i++;
	}
      }
      else
//////////////////////////////////////
      {
	if(rxmod==0)
	{
	  if(rxcnt>26)
	    rxcnt=0;
	  mod0_buf[rxcnt]=rxdata;
	  rxcnt++;
	  if(rxcnt==26)
	  {
	    chksum=0;
	    for(i=0;i<24;i++)
	      chksum+=mod0_buf[i];
	    temp.a[0]=mod0_buf[24];
	    temp.a[1]=mod0_buf[25];
	    if(chksum==temp.i)
	    {
	      transfer_in();
	      transfer_out();
	      if(rxmod_buf!=0)
		clrscr();
	      rxmod_buf=rxmod;
	      disp_timer();
	      setf=0;
	    }
	  }
	}
	else if(rxmod==1)
	{
	  if(rxcnt>70)
	    rxcnt=0;
	  mod1_buf[rxcnt]=rxdata;
	  rxcnt++;
	  if(rxcnt==70)
	  {
	    chksum=0;
	    for(i=0;i<68;i++)
	      chksum+=mod1_buf[i];
	    temp.a[0]=mod1_buf[68];
	    temp.a[1]=mod1_buf[69];
	    if(chksum==temp.i)
	    {
	      for(i=0;i<34;i++)
	      {
		temp.a[0]=mod1_buf[i*2];
		temp.a[1]=mod1_buf[i*2+1];
		errval[i]=temp.i;
	      }
	      rxmod_buf=rxmod;
	    }
	  }
	}
	else if(rxmod==2)
	{
	  if(rxcnt>92)
	    rxcnt=0;
	  mod2_buf[rxcnt]=rxdata;
	  rxcnt++;
	  if(rxcnt==92)
	  {
	    chksum=0;
	    for(i=0;i<90;i++)
	      chksum+=mod2_buf[i];
	    temp.a[0]=mod2_buf[90];
	    temp.a[1]=mod2_buf[91];
	    if(chksum==temp.i)
	    {
	      for(i=0;i<45;i++)
	      {
		temp.a[0]=mod2_buf[i*2];
		temp.a[1]=mod2_buf[i*2+1];
		errdn[i]=temp.i;
	      }
	      if(rxmod_buf!=rxmod)
	      {
		clrscr();
		disp_errstr();
	      }
	      disp_errset(errset);
	      rxmod_buf=rxmod;
	      setf=1;
	    }
	  }
	}
      }
    }
}

void transfer_out()
{
  int i,j;
  for(i=0;i<24;i++)
  {
    j=outtf[i];

    if(j==0)
      continue;
    j--;
    if (mod0_buf[i/8] & bit_trans[i%8])
      out_icon[j].flag=1;
    else
      out_icon[j].flag=0;
  }
}

void transfer_in()
{
  int i,j;
  for(i=0;i<72;i++)
  {
    j=intf[i];
    if(j==0)
      continue;
    j--;
    if (mod0_buf[i/8+3] & bit_trans[i%8])
      in_icon[j].flag=1;
    else
      in_icon[j].flag=0;
  }
}

void disp_timer()
{
  TEMP timer;
  char str[20];
  static int tt=0;
  int i,color;
  timer.a[0]=mod0_buf[14];
  timer.a[1]=mod0_buf[15];
  sprintf(str,"T-U22=%-6d",timer.i);
  _spoke1(str,10,2,15,0);
  timer.a[0]=mod0_buf[16];
  timer.a[1]=mod0_buf[17];
  sprintf(str,"T-U23=%-6d",timer.i);
  _spoke1(str,27,2,15,0);
  timer.a[0]=mod0_buf[22];
  timer.a[1]=mod0_buf[23];
  sprintf(str,"T-U27=%-6d",timer.i);
  _spoke1(str,44,2,15,0);
  timer.a[0]=mod0_buf[18];
  timer.a[1]=mod0_buf[19];
  sprintf(str,"T-U25=%-6d",timer.i);
  _spoke1(str,10,3,15,0);
  timer.a[0]=mod0_buf[20];
  timer.a[1]=mod0_buf[21];
  sprintf(str,"T-U24=%-6d",timer.i);
  _spoke1(str,27,3,15,0);

  color=15;
  i=0;
  if(mod0_buf[12]&0x01)
  {
    i=1;
    color=3;
  }
  sprintf(str,"G=%d",i);
  _spoke1(str,40,3,color,0);

  color=15;
  i=0;
  if(mod0_buf[12]&0x02)
  {
    i=1;
    color=3;
  }
  sprintf(str,"TOUT=%d",i);
  _spoke1(str,44,3,color,0);








  tt++;
  if(tt>=100)
  tt=0;
  sprintf(str,"%-2d",tt);
  _spoke1(str,2,2,15,0);
}




void disp_errstr()
{
  int i;
  for(i=0;i<21;i++)
  {
     _spoke1(err_str[i],5,4+i,9,0);
  }
}

void disp_errset(int set)
{
  int i,j=0,color;
  char str[20];
  float buf;
  for(i=0;i<16;i++)
  {
     j++;
     if(j==set)
       color=1;
     else
       color=0;
     buf=float(errdn[i]);
     buf=buf-2048.0;
     buf=buf/2048.0*10.0 ;
     sprintf(str,"1: %4.1f",buf);
     _spoke1(str,32,4+i,2,color);
  }
  for(i=0;i<16;i++)
  {
     j++;
     if(j==set)
       color=1;
     else
       color=0;
     buf=float(errdn[i+16]);
     buf=buf-2048.0;
     buf=buf/2048.0*10.0 ;
     sprintf(str,"2: %4.1f",buf);
     _spoke1(str,52,4+i,2,color);
  }

  for(i=0;i<5;i++)
  {
     j++;
     if(j==set)
       color=1;
     else
       color=0;
     sprintf(str,"TIM LIM=%-6d",errdn[40+i]);
     _spoke1(str,40,3+i+17,15,color);
  }
}

void disp_errval()
{
  static int i=0;
  char str[20];
  int color,j;
  float buf;
  i++;
  if(i>=32)
   i=0;
  j=errval[32];
  if(i>=16)
    j=errval[33];
  if((i/8)&1)
    j=j>>8;
  j=j&0x00ff;

  color=3;
  if(j & bit_trans[i%8] )
    color=4;

  if(i<16)
  {
    buf=float(errval[i]);
    buf=buf-2048.0;
    buf=buf/2048.0*10.0 ;
    sprintf(str,"V= %4.1f V",buf);
    _spoke1(str,40,4+i,color,0);
  }
  else
  {
    buf=float(errval[i]);
    buf=buf-2048.0;
    buf=buf/2048.0*10.0;
    sprintf(str,"V= %4.1f V",buf);
    _spoke1(str,60,4+i-16,color,0);
  }
}


char *input_bar(char *fstr,int xx,int yy)
{
  int i,j,k,l,m,n;
  int x,y;
  int buf;
  int cursor_flag=1;
  union KB key;
  char color_file_name[128];
  char color_file_temp[64];
  char temp;
  m=0;
  FILE *fp;
  int first=0;
input_1_begin:
    first=0;
    _cursor(15,14);
    _spoke1("       ",xx,yy,15,1);
    _spoke1(fstr,xx+1,yy,15,2);
    strcpy(color_file_name,fstr);
    k=strlen(fstr);
    x=xx+1;
    y=yy;
    gotoxy(x,y);
    i=k;
    while(1)
      {
      key.i=bioskey(0);
      if(key.ch[0])
	{
	switch(key.ch[0])
	  {
	  case CR:
		  buf=strlen(color_file_name);
		  if(buf==0||buf>6)
		    goto input_1_begin;
		  _cursor(15,0);
		  _spoke1("         ",xx,yy,0,0);
		  return color_file_name;
	  case ESC:
		  _cursor(15,0);
		  _spoke1("         ",xx,yy,0,0);
		  return fstr;
	  case BS:
		  first=1;
		  i--;
		  if(i<0)
		    i=0;
		  else
		  {
		    for(l=i;color_file_name[l]!='\0';l++)
		      color_file_name[l]=color_file_name[l+1];
		    _spoke1("       ",xx,yy,15,1);
		    _spoke1(color_file_name,xx+1,yy,15,1);
		    gotoxy(i+xx+1,yy);
		  }
		  break;
	  default:
		  buf=strlen(color_file_name);
		  if(buf>=5)
		    break;
		  if(!first)
		  {
		    i=0;
		    color_file_name[i]='\0';
		  }
		  first=1;
		  if(cursor_flag)
		  {
		    if(color_file_name[i]=='\0')
		      color_file_name[i+1]='\0';
		    color_file_name[i]=key.ch[0];
		  }
		  else
		  {
		    l=i;
		    while(color_file_name[l]!='\0')
		    {
		      temp=color_file_name[l];
		      color_file_name[l]=key.ch[0];
		      key.ch[0]=temp;
		      l++;
		    }
		    color_file_name[l]=key.ch[0];
		    color_file_name[l+1]='\0';
		  }
		  _spoke1("       ",xx,yy,15,1);
		  if(i>6)
		    m++;
		  for(n=0;n<7;n++)
		    color_file_temp[n]=color_file_name[m+n];
		  color_file_temp[n]='\0';
		  _spoke1(color_file_temp,xx+1,yy,15,1);
		  i++;
		  if((i+m)<=8)
		    gotoxy(i+xx+1-m,yy);
		  break;
	  }

	}
      else
	{
	switch (key.ch[1])
	  {
	  case LEFT:
		  first=1;
		  if(i>0)
		    i--;
		  _spoke1("       ",xx,yy,15,1);
		  _spoke1(color_file_name,xx+1,yy,15,1);
		  gotoxy(i+xx+1,yy);
		  break;
	  case RIGHT:
		  first=1;
		  i++;
		  if(i>strlen(color_file_name))
		  i--;
		  _spoke1("       ",xx,yy,15,1);
		  _spoke1(color_file_name,xx+1,yy,15,1);
		  gotoxy(i+xx+1,yy);
		  break;
	  case DEL:
		  if(color_file_name[i]=='\0')
		    break;
		  for(l=i;color_file_name[l]!='\0';l++)
		    color_file_name[l]=color_file_name[l+1];
		  _spoke1("       ",xx,yy,15,1);
		  _spoke1(color_file_name,xx+1,yy,15,1);
		  break;
	  case INS:
		  if(cursor_flag)
		    {
		    cursor_flag=0;
		    _cursor(15,1);
		    }
		  else
		    {
		    cursor_flag=1;
		    _cursor(15,14);
		    }
		  break;
	  }
	}
      }
}

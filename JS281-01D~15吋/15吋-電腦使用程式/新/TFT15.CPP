#include "fileh.h"
#include "grapt.h"
#include <math.h>

#define timerI 0x1c
#define com4I 0x74
#define com2I 0x0b
#define com1I 0x0c

#define IMR 0x21  //8259 mask interrupt register port
#define ICR 0x20  //8259 control port
#define IRQ3 0xf7 //com2 //   to mask the imr
#define IRQ4 0xef //com1 //
#define EOI  0x20 //enabl int //

#define TXMODE 0                 //0:ATBM   1:TX   2:ESE
#define PRESS_CNT_VALUE 30
#define PARAMETER_X 10
#define PARAMETER_Y 200
#define TOTAL_SEG 60
#define SIMULATION 0      //0:NORMAL  1:PWR ON  2:HV ON  3:PLS ON 1%
			  //4: 2%  5: 3%  6: 4%  7: 5%  8: 6%
#include "tft15.h"
#define VERS "931125"
#define DISP_TIM 2


int smod_f=-1;
int auto_test=1,logo=1,delnoise=1,delnoise1=1,jong=0;
int sss,ssx;
int ch_eng=1,ch_eng_buf=0;             //1:chinese   0:english
int txmode=TXMODE;
int true=1;

int debug=0,seg_no=0,seg_no1=0,seg_no1_old=-1,first_p=1,first_pp=0;
int rxcnt,chksum;
int status_cnt,status_temp=-1;
unsigned char rxbuf[100];
int a109_s[48];
int a109_v[48];
int rxin[8];
int rxinf[8];
FILE *sdataf;
int seekp;
int sdata_cnt,saved;

unsigned char com2m[300];
int com2m_f,ttt;
unsigned char chks;
MS ms;

char teststr[][20]={  "檢修步驟:",
		      "測  試  中 .....",
		      "測  試  完  成",
		      "測  試  失  敗" };


long doc_offset[50];

char ledstr[60][20];
char meter_adj[22][20];

int input_yellow[14]={ 7,8,14,36,37,43,44,48,54,55,56,60,61,62}; //黃燈的位置
int output_red[3]={ 4,14,15 };                                   //紅燈的位置
int output_yellow[6]={ 6,7,9,13,16,17 };                         //黃燈的位置
char outputstr[24][16];

FILE *fp16f,*fp24f,*fpdoc,*fpscal;                //16*16  24*24  檢修檔指標
LED led[48];                                      //宣告led(37)
int ledv[48];                                     //led亮滅狀態
int test_x,test_y,test_flag,err_flag;

char ledv_tbl[16]={ 47,14,16,15,17,18,19,47,     //rs232對應ledv值 (47:沒用)
		    47,21,22,23,24,25,47,20 };           //故障燈號

BUTTON but[50];                                  //宣告but(50)
int butv[50];                                    //but按下或放開狀態

SEGMENT seg[TOTAL_SEG];                          //宣告seg(21)
int segv[TOTAL_SEG];                             //表頭值(rs232傳來的值)
int segv_buf[TOTAL_SEG];
int segve[TOTAL_SEG];                            //異常旗標
int segv_scal[28];
int segv_scalb[8];                               //range of error
int set_data;
int passed;
/* (原始設定值)
int segv_scal[24]={ 5050,750,1000,1000,1000,          //A->D 放大值
		    3417,2461,2066,500,480,
		    263,276,280,273,293,
		    1000,1000,1000,1000,1000,
		    1000,1000,1000,1000,};
*/
int segv_offset[24]={    0,   0,   0,  27,   0,            //補償值
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0      };

int segv_local[48]={    3900,4150,      //beam V        ;seg[0] 正常值範圍
			500,700,        //coll v        ;seg[1]
			130,170,        //peak1 beam I  ;seg[2]
			0,150,          //peak1 body I  ;seg[3]
			0,600,         //reg. V        ;seg[4]
			2600,2900,      //inverter V    ;seg[5]
			1000,1400,      //sol1 V        ;seg[6]
			250,340,        //vac-ion1 V    ;seg[7]
			20,200,         //inverter I    ;seg[8]
			220,280,        //sol1 I        ;seg[9]
			0,600,          //vac-ion1 I    ;seg[10]
			40,60,          //+5V  PSB      ;seg[11]
			140,160,        //+15V PSB      ;seg[12]
			-160,-140,      //-15V PSB      ;seg[13]
			220,260,        //+25V PSB      ;seg[14]
			40,60,          //+5V  PSA      ;seg[15]
			140,160,        //+15V PSA      ;seg[16]
			-160,-140,      //-15V PSA      ;seg[17]
			220,260,        //+25V PSA      ;seg[18]
			250,340,        //vac-ion2 V    ;seg[19]
			0,600,          //vac-ion2 I    ;seg[20]
			300,600,        //timer         ;seg[21]
			300,600,        //no use
			300,600 };      //no use

BUTTON input[68];        //A101 輸入群組
int inputv[68];          //亮滅狀態旗標(取自rs232)
BUTTON output[24];       //A101 輸出群組
int outputv[24];         //亮滅狀態旗標(取自rs232)
int inputf[68];
int inputf_buf[68];
int outputf[24];
int outputf_buf[24];

int dirop[48]={	0,1,1,1,0,1,1,0,  1,0,0,1,0,1,0,1,
		1,1,1,1,0,1,1,1,  1,1,0,1,1,0,1,0,
		0,0,0,0,0,0,0,0,  0,0,0,0,0,0,0,0, };

char inputv_tbl[72]={   60,61,62,54,55,56,48,43, //0
			44,42,50,49,36,37, 2,26, //8
			18,19,20,12,13, 7, 8, 0, //16
			 1,63,64,65,59,51,52,53, //24
			45,46,47,39,40,41,33,34, //32
			35,27,28,29,21,22,23,15, //40
			16,17, 9, 3, 4, 5,66,66, //48        // ;66
			38,30,57,58,10,11,25,32, //56
			31,24,14, 6,66,66,66,66   };  //66 沒用

char inputvo_tbl[68]={  23,24,14,51,52,53,67,21,
			22,50,60,61,19,20,66,47,
			48,49,16,17,18,44,45,46,
			65,62,15,41,42,43,57,64,
			63,38,39,40,12,13,56,35,
			36,37, 9, 7, 8,32,33,34,
			 6,11,10,29,30,31, 3, 4,             // ;66
			 5,58,59,28, 0, 1, 2,25,
			26,27,54,55,              };  //66 沒用

char outputv_tbl[24]={  23,21,19,18, 5,22, 7, 1,16, 8,    //rs232 轉換對應表
			13,14,17, 4, 2,20,11, 0,12, 9,
			15, 6, 3,10                    };

char outputvo_tbl[24]={  17, 7,14,22,13, 4,21, 6, 9,19,    //rs232 轉換對應表
			23,16,18,10,11,20, 8,12, 3, 2,
			15, 1, 5, 0                    };

segi_tbl[29]={   0, 1, 2, 3, 4, 5, 7,10,11,12,
		13,14,15,16,17,18,21,30,31,32,
		33,34,35,36, 6, 8, 9,19,20	     };

BUTTON testm[TEST_NO];         //宣告自測燈號的資料結構
int testmv[TEST_NO];

void interrupt (*old_proc_com4I)( ... );
void interrupt (*old_proc_com2I)( ... );

int itemp_cnt,iflag,itx,ity;
unsigned char ibuf;
unsigned char itemp[10];

int timer_cnt;
int com4_cnt;
int touch_cnt;
int test_cnt;
int push_cnt;
int rxmod;
void interrupt new_proc_timerI( ... );        //中斷副程式
void interrupt new_proc_com4I( ... );         //觸控面板副程式
void interrupt new_proc_com2I( ... );         //觸控面板副程式
void read_segscal();
void write_segscal();
void testprg_doc(int hander,int color);
void getdoc_offset();
void docread(int x,int y,int color,int dispi);
void chprint(int x,int y,unsigned char *buf,int width,int byte,int color);
void chstr16(int x,int y,unsigned char *str,int color);
void chstr16c(int x,int y,unsigned char *str,int color);
void chstr24(int x,int y,unsigned char *str,int color);
void puttextxy(int x,int y,char *str,int color);
void puttextxy(int x,int y,char *str,int color,int offset);
void putledstr(LED led,int x,int y,char *str,int statue);
void show_num(int x,int y,float scal,int num,int fcolor,int bcolor,int solid);
void show_seg(SEGMENT &seg,int x,int y,int valu,int errflag);
void show_tim(SEGMENT &seg,int x,int y,long valu,int errflag);
void show_but(BUTTON &but,int x,int y,int statue);
void show_led(LED &led,int x,int y,int statue);
void show_color();
void init_led();
void disp_led(int statue);
void disp_but(int statue);
void disp_seg(int statue);
void disp_a101();
void disp_testm(int statue);
void init_but();
void init_seg();
void init_input();
void init_output();
void init_allv();
void init_testm();
void init_rs232();
void enable_com2I();
void disable_com2I();
void rx232();
long password(int x,int y,char *str,int point);
void a109();
void strprg();
void chksave();
void rdata();

void main()
{
  union REGS regs;
  void interrupt (*old_proc_timerI)( ... );
  int i,j,k,tmod,color;
  int x,y,offsetx,offsety;
  char* str;
  union KB key;

  sdataf=fopen("history.dat","r+b");
  if(sdataf==NULL)
    {
    sdataf=fopen("history.dat","w+b");
    if(sdataf==NULL)
    {
      printf("cannot open file of sdata");
      exit(0);
    }
    seekp=0;
    fwrite(&seekp,sizeof(int),1,sdataf);
  }
  else
  {
    fseek(sdataf,0l,0);
    fread(&seekp,2,1,sdataf);
  }

////////////////////////////////////////////////////////////////
  fp16f=fopen("ch15_16.myf","rb");             //開啟15*16字型檔
  if(fp16f==NULL)
  {
    printf("\n\n    cannot open ch15_16.myf ");
    getch();
    exit(0);
  }
  fp24f=fopen("ch24_24.myf","rb");            //開啟24*24字型檔
  if(fp24f==NULL)
  {
    printf("\n\n    cannot open ch24_24.myf ");
    getch();
    exit(0);
  }
  if(txmode==0)                               //依照模式開啟檢修檔
    fpdoc=fopen("doc_atbm.txt","r");
  else if (txmode==1)
    fpdoc=fopen("doc_tx.txt","r");
  else
    fpdoc=fopen("doc_ese.txt","r");
  if(fpdoc==NULL)
  {
    printf("\n\n    cannot open doc.txt ");
    getch();
    exit(0);
  }
  read_segscal();
////////////////////////////////////////////////////////////////////
  init_allv();                             //設定各項初始值
  old_proc_timerI=getvect(timerI);         //儲存舊有timerI中斷值
  old_proc_com4I=getvect(com4I);           //儲存舊有com4I中斷值
  old_proc_com2I=getvect(com2I);           //儲存舊有com2I中斷值
  disable();                           //disable任何輸出的中斷值
  setvect(timerI,new_proc_timerI);     //呼叫中斷副程式        <<
  setvect(com4I,new_proc_com4I);       //呼叫觸控面板副程式
  setvect(com2I,new_proc_com2I);       //呼叫觸控面板副程式
  outportb(0x021,0x00);                //interrupt enable reg
  enable();                            //enable任何輸出的中斷值
////////////////////////////////////////////////////////////////////
  svgainitg("c:\\bgi");           //觸控面板1024*768驅動程式
//  svgainitg(".");                   //觸控面板1024*768驅動程式
  outportb(0x2eb,0x80);               //dlab =1 address 3 bit 7
  outportb(0x2e8,0x0c);               //boudrate=9600   lsb
  outportb(0x2e9,0x00);               //                msb
  outportb(0x2eb,0x03);
  outportb(0x2ec,0x03);               //moden control reg
  outportb(0x2e9,0x00);               //interrupt enable reg
  init_rs232();                       //設定傳輸協定
  enable_com2I();

main_loop:
  if(outputv[22]==0 && outputv[23]==0) auto_test=1;
  outportb(0x3f8,0x3c);
  delay(10);
  outportb(0x3f8,0x00);
  status_temp=-1;
  if(ch_eng!=ch_eng_buf)
  {
    strprg();
    ch_eng_buf=ch_eng;
  }
//******************************************************************
  init_seg();                        //設定seg的各項屬性初始值
  init_but();                        //設定but的各項屬性初始值
  init_led();                        //設定led的各項屬性初始值
  init_input();                      //設定input的各項屬性初始值
  init_output();                     //設定output的各項屬性初始值

//******************************************************************
  setbkcolor(BLACK);
  setcolor(4);                          //畫面長方形邊框(紅)
  setlinestyle(0,0,1);
  gline(0,0,0,767);
  gline(0,0,1023,0);
  gline(1023,0,1023,767);
  gline(0,767,1023,767);
  setfillstyle(SOLID_FILL,0x20);        //上半部背景顏色(藍)
  gbar(1,1,1022,410);
  setfillstyle(SOLID_FILL,0x1a);        //上半部背景顏色(灰)
  gbar(1,411,1022,766);
  setcolor(0);                          //黑
  line(1,410,1022,410);                 //中央線
  setfillstyle(SOLID_FILL,0x0F);
  gbar(1,411,1022,413);
  setfillstyle(SOLID_FILL,0x2B);
  line(1,414,1022,414);
  gbar(1,415,1022,417);
  setfillstyle(SOLID_FILL,0x00);
  gbar(1,418,1022,420);
  if(logo)
    {
     chstr24(122,192,"中 山 科 學 研 究 院",0x73);
     chstr24(122,227,"發 射 機 顯 控 面 板",0x73);
     chstr24(120,190,"中 山 科 學 研 究 院",0x2b);
     chstr24(120,225,"發 射 機 顯 控 面 板",0x2b);
    }

  disp_seg(1);                         //畫seg(表頭),but(按鈕),led(燈號)
  disp_but(1);
  disp_led(1);


  while(1)                             //無限迴圈
  {
    if(com2m_f==1)
    {
      chks=0;
      for(i=0;i<256;i++)
      {
	chks+= com2m[i] ;
	if(com2m[i]==0x41)
	  com2m[i]=0x0a;
	else if(com2m[i]==0x42)
	 com2m[i]=0x0b;
	else if(com2m[i]==0x43)
	 com2m[i]=0x0c;
	else if(com2m[i]==0x44)
	 com2m[i]=0x0d;
	else if(com2m[i]==0x45)
	 com2m[i]=0x0e;
	else if(com2m[i]==0x46)
	 com2m[i]=0x0f;
      }
      if(!(chks & 0x0f))
      {
	for(i=0;i<13;i++)
	{
	  ms.a[i*2]=(com2m[i*4+1]&0x0f)+(com2m[i*4+2]&0x0f)*16;
	  ms.a[i*2+1]=(com2m[i*4+3]&0x0f)+(com2m[i*4+4]&0x0f)*16;
	}
	segv[30]=ms.msd.v0;    //三相電壓
	segv[32]=ms.msd.v1;
	segv[31]=ms.msd.v2;

	segv[33]=ms.msd.a0;    //三相電流
	segv[34]=ms.msd.a1;
	segv[35]=ms.msd.a2;

// SET DUTY CYCLE
	sss=(segv[33]+segv[34]+segv[35])/3;
	ssx=0;segve[36]=0;
	if(sss<=24+ssx) segv[36]=0;
	if(sss>24+ssx && sss<=32+ssx) segv[36]=5;
	if(sss>32+ssx && sss<=39+ssx) segv[36]=10;
	if(sss>39+ssx && sss<=47+ssx) segv[36]=15;
	if(sss>47+ssx && sss<=56+ssx) segv[36]=20;
	if(sss>56+ssx && sss<=64+ssx) segv[36]=25;
	if(sss>64+ssx && sss<=73+ssx) segv[36]=30;
	if(sss>73+ssx && sss<=82+ssx) segv[36]=35;
	if(sss>82+ssx && sss<=90+ssx) segv[36]=40;
	if(sss>96+ssx && sss<=100+ssx) segv[36]=45;
	if(sss>100+ssx && sss<=108+ssx) segv[36]=50;
	if(sss>108+ssx && sss<=116+ssx) segv[36]=55;
	if(sss>116+ssx && sss<=124+ssx) segv[36]=60;
	if(sss>124+ssx && sss<=132+ssx) segv[36]=65;
	if(sss>132+ssx && sss<=140+ssx) segv[36]=70;
	if(sss>140+ssx && sss<=148+ssx) segv[36]=75;
	if(sss>148+ssx && sss<=156+ssx) segv[36]=80;
	if(sss>156+ssx && sss<=164+ssx) segv[36]=85;
	if(sss>164+ssx) segv[36]=90;
	if(segv[36]>60) segve[36]=1;
      }
      com2m_f=0;
    }
    rx232();
      
    if(auto_test==1 &&  segv[21] == 60)
    goto test_self;  //self test auto

    if(rxin[0]==1)
    {
      rxin[0]=0;
      rxinf[0]++;
      if(rxinf[0]%2)
	setcolor(15);
      else
	setcolor(0);
     settextstyle(0,0,1);
     outtextxy(1000,750,"RX");     //?
    }
    key.i=0;
    while(bioskey(1))                     //偵測是否有按鍵按下
    {
      key.i=bioskey(0);                   //儲存值
    }
      if(iflag) //0x01                    //若第一個位元為1,則表有效資料進入
    {
      touch_cnt=0;                        //begin to count
      push_cnt++;
      if(true)
      {
	if(true)
	{
	  x=itx;
	  y=ity;
	  if(iflag==1)          //touch
	  {
//	    sound(1500);
	    i=1 ;               //i=1 means disable
	  }
	  else                  //elo.a[2]==4
	  {                     //no touch
	    i=0;                //i=0 means enable
	    nosound();
	    if(outputv[21]==0)
	      butv[0]=1;                    //at HV on status
	  }
	  iflag=0;

	  if(outputv[21]==1)               //HV off
	  {
	    if((x>but[0].locx) && (x<but[0].locx+but[0].hlen) &&
		(y>but[0].locy) && (y<but[0].locy+but[0].vlen))
	    {
	      butv[0]=i;
	      if(i)  sound(1500);         //disable; beep to warning
	      if(i==0) goto test_self;   //enable goto self_test
	    }
	  }
//read history
	  if((x>but[49].locx) && (x<but[49].locx+but[49].hlen) &&
	      (y>but[49].locy) && (y<but[49].locy+but[49].vlen))
	  {
	    butv[49]=i;
	    if(i)  sound(1500);
	    if(i==0)
	    {
	      rdata();
	      goto main_loop;
	    }
	  }

	  if((x>but[1].locx) && (x<but[1].locx+but[1].hlen) &&
	      (y>but[1].locy) && (y<but[1].locy+but[1].vlen))
	  {
	    butv[1]=i;
	    if(i)  sound(1500);
	    if(i==0)
	    {
	      disp_a101();
	      goto main_loop;
	    }
	  }
	  if((x>but[44].locx) && (x<but[44].locx+but[44].hlen) &&
	      (y>but[44].locy) && (y<but[44].locy+but[44].vlen))
	  {
	    butv[44]=i;
	    if(i)  sound(1500);
	    if(i==0)
	    {
	     ch_eng=ch_eng^1;
	     goto main_loop;
	    }
	  }

	  if((x>but[14].locx) && (x<but[14].locx+but[14].hlen) &&    //meter adj
	      (y>but[14].locy) && (y<but[14].locy+but[14].vlen))
	  {
	    if(passed)
	    {
	      if(!butv[14])
	      {
		butv[14]=1;logo=0;
		seg_no=0;
		goto main_loop;
	      }
	    }
	    else
	    {
	      if(password(400,100,"INPUT PASSWORD",0)==1234)
	      {
		butv[14]=1;logo=0;
		seg_no=0;
		passed=1;
	      }
	      goto main_loop;
	    }
	  }

	  if((x>but[15].locx) && (x<but[15].locx+but[15].hlen) &&    //threshold adj
	      (y>but[15].locy) && (y<but[15].locy+but[15].vlen))
	  {
	    if(i)
	      sound(1500);
	    if(i==0)
	     {
	      a109();
	      goto main_loop;
	     }
	  }

	  if((x>but[10].locx) && (x<but[10].locx+but[10].hlen) &&
	      (y>but[10].locy) && (y<but[10].locy+but[10].vlen))
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x27);
	    }
	    butv[10]=i;     //windows arc test
	  }
	  if((x>but[11].locx) && (x<but[11].locx+but[11].hlen) &&
	      (y>but[11].locy) && (y<but[11].locy+but[11].vlen))
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x13);
	    }
	    butv[11]=i;    //twt arc test
	  }
	  if((x>but[12].locx) && (x<but[12].locx+but[12].hlen) &&
	      (y>but[12].locy) && (y<but[12].locy+but[12].vlen))
	  {
	    if(i)  sound(1500);
	    else  if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x9e);       // fault reset
	    }
	    butv[12]=i;
	  }

	  if((x>but[2].locx) && (x<but[2].locx+but[2].hlen) &&
	      (y>but[2].locy) && (y<but[2].locy+but[2].vlen))
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x38);      //power on
	    }
	    butv[2]=i;
	  }
	  if((x>but[3].locx) && (x<but[3].locx+but[3].hlen) &&
	      (y>but[3].locy) && (y<but[3].locy+but[3].vlen))
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x49);      // power off
	      auto_test=1;
	    }
	    butv[3]=i;
	  }
	  if((x>but[4].locx) && (x<but[4].locx+but[4].hlen) &&
	      (y>but[4].locy) && (y<but[4].locy+but[4].vlen))
	  {
	    if(i)
	      sound(1500);
	    else  if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x5a);      // hv on
	    }
	    butv[4]=i;
	  }
	  if((x>but[5].locx) && (x<but[5].locx+but[5].hlen) &&
	      (y>but[5].locy) && (y<but[5].locy+but[5].vlen))
	  {
	    if(i)
	      sound(1500);
	    else  if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x6b);          //hv off
	    }
	    butv[5]=i;
	  }
	  if((x>but[6].locx) && (x<but[6].locx+but[6].hlen) &&
	      (y>but[6].locy) && (y<but[6].locy+but[6].vlen))
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x7c);           //pulse on
	    }
	    butv[6]=i;
	  }
	  if((x>but[7].locx) && (x<but[7].locx+but[7].hlen) &&
	      (y>but[7].locy) && (y<but[7].locy+but[7].vlen))
	  {
	    if(i)
	      sound(1500);
	    else  if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x8d);         //pulse off
	    }
	    butv[7]=i;
	  }

	  if((x>but[8].locx) && (x<but[8].locx+but[8].hlen) &&
	      (y>but[8].locy) && (y<but[8].locy+but[8].vlen))
	  {
	   if(push_cnt>3*PRESS_CNT_VALUE)  passed=1;       //disable password
	  }

	  if((x>but[9].locx) && (x<but[9].locx+but[9].hlen) &&
	      (y>but[9].locy) && (y<but[9].locy+but[9].vlen))
	  {
	   if(push_cnt>3*PRESS_CNT_VALUE)  passed=0;       //enable password
	  }

//////////////////////////////////////////////////////////////////
//meter adj
      if(butv[14]==1)
      {
      for(k=0;k<4;k++)
	    if((x>but[k+24].locx) && (x<but[k+24].locx+but[k+24].hlen) &&
		(y>but[k+24].locy) && (y<but[k+24].locy+but[k+24].vlen))
	    {
	      butv[k+24]=i;
	      if(i)          sound(1500);
	      if(i==0) segv_scal[seg_no]=segv_scal[seg_no]+pow(10,(3-k));
	    }
      for(k=0;k<4;k++)
	    if((x>but[k+28].locx) && (x<but[k+28].locx+but[k+28].hlen) &&
		(y>but[k+28].locy) && (y<but[k+28].locy+but[k+28].vlen))
	    {
	      butv[k+28]=i;
	      if(i)          sound(1500);
	      if(i==0) segv_scal[seg_no]= segv_scal[seg_no]-pow(10,(3-k));
	    }

	    if((x>but[32].locx) && (x<but[32].locx+but[32].hlen) &&
		(y>but[32].locy) && (y<but[32].locy+but[32].vlen))
	    {
	      butv[32]=i;
	      if(i)  sound(1500);   //disable; beep to warning
	      if(i==0)
	      {
		butv[14]=0;logo=1;
		write_segscal();
		goto main_loop;
	      }
	    }
	    if((x>but[43].locx) && (x<but[43].locx+but[43].hlen) &&
		(y>but[43].locy) && (y<but[43].locy+but[43].vlen))
	    {
	      butv[43]=i;
	      if(i)  sound(1500);   //disable; beep to warning
	      if(i==0)
	      {
		butv[14]=0;logo=1;
		goto main_loop;
	      }
	    }
      }
/////////////////////////////////////////////////////////////////////////
    //5:30 quickly set
	  if((x>seg[21].locx) && (x<seg[21].locx+seg[21].wx) &&
	    (y>seg[21].locy) && (y<seg[21].locy+seg[21].wy) )  //pressed seg[21]
	  {
	    if(i)
	      sound(1500);
	    else if(push_cnt>PRESS_CNT_VALUE)
	    {
	      outportb(0x3f8,0x2b);
	      delay(10);
	      outportb(0x3f8,0x8e);
	    }
	  }

	 if(butv[14]==1)           //meter adj
	  {
	   for(j=0;j<19;j++)       //search which segment be choiced
	    {
	      if((x>seg[j].locx) && (x<seg[j].locx+13*seg[j].byte*seg[j].scal) &&
		(y>seg[j].locy) && (y<seg[j].locy+7*seg[j].byte*seg[j].scal) )
	       {
		 seg_no=j;
		 first_p=1;
		 break;
	       }
	    }
	  }
//////////////////////////////////////////////////////////////////
	}     //if((elo.a[2]==1)||(elo.a[2]==4))
      }       //if((elo.a[0]==85)||(elo.a[1]==84))
    }         //if(elodata0 & 0x01)
  else            //no data in
    {
      if(touch_cnt>2)        //2 (how long?)  prevent the key be locked
       {
	nosound();
	if(outputv[21]==1)   butv[0]=0;
	butv[1]=0;
	butv[2]=0;
	butv[3]=0;
	butv[4]=0;
	butv[5]=0;
	butv[6]=0;
	butv[7]=0;
	butv[10]=0;
	butv[11]=0;
	butv[12]=0;
	push_cnt=0;
      }            //if(touch_cnt>2)
    }              //else

    if(outputv[21]==0)    butv[0]=1;
    if(outputv[22]==1)
      {
       for(j=0;j<37;j++)   segv[j]=0;
      }
    if(segv[4]<0 || segv[4]>900) segv[4]=0;

      disp_seg(0);
      disp_but(0);
      disp_led(0);

    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  if(sdataf!=NULL)
	  {
	   fclose(sdataf);
	  }
	  goto quit;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case INS:
	  break;
	case F1:
	  ch_eng=ch_eng^1;
	  goto main_loop;
	case F2:
	  goto test_self;
	case F3:
	  disp_a101();
	case F4:
	  butv[14]=1;
	  break;
	case F5:
	  butv[15]=1;
	  first_pp=1;
	  a109();
	  goto main_loop;
	case F6:
	  rdata();
	  goto main_loop;
      }
    }
  }


test_self:
  auto_test=0;
  init_testm();
  test_flag=1;
  err_flag=0;
  setfillstyle(SOLID_FILL,7);
  gbar(0,0,1023,579);
  setfillstyle(SOLID_FILL,0);
  gbar(0,580,1023,767);
  setlinestyle(0,0,3);
  setcolor(1);
  rectangle(1,580,1022,766);
  getdoc_offset();
  disp_testm(1);
  chstr24(400,30,teststr[1],1);
  test_x=0;
  test_y=0;
  test_cnt=0;
  while(1)
  {
    rx232();
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    if(iflag)
    {
      if(true)
      {
	if(true)
	{
	  x=itx;
	  y=ity;
	  if(iflag==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
	  iflag=0;
	  if((x>but[23].locx) && (x<but[23].locx+but[23].hlen) &&
	       (y>but[23].locy) && (y<but[23].locy+but[23].vlen))
	  {
	    if(tmod)
	     sound(1500);
	     butv[23]=tmod;
	     if(tmod==0)
	       goto main_loop;
	  }
	}
      }
    }
    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  goto quit;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case INS:
	  break;

	case F3:
	  {
	   goto main_loop;
	  }
      }
    }
    if(test_flag)
    {
      if(test_cnt==3)
      {
	test_cnt++;
	testm[test_x].color0=0x74 ;//0x5c;  dark yellow
	testm[test_x].color1=0x74 ;//0x0e;	testm[test_x].color2=0x74 ;//0x74;
	testmv[test_x]=testmv[test_x]^1;
      }
      if(test_cnt==8)
      {
	test_cnt++;
	err_flag=0;
	if(testmvb[test_x] != testmvb_k[test_x])
	  err_flag=1;
	if(err_flag)
	{
	  testm[test_x].color0=0x28 ;//0x5c;  light red
	  testm[test_x].color1=0x28 ;//0x0e;
	  testm[test_x].color2=0x28 ;//0x74;
	  testmv[test_x]=testmv[test_x]^1;
	  test_flag=0;               //stop test_self

	  testprg_doc(test_x,0x0c);
	  chstr24(400,30,teststr[1],7);
	  chstr24(400,30,teststr[3],0x28);
	}
	else
	{
	  testm[test_x].color0=0x2e ;//0x5c;  light green
	  testm[test_x].color1=0x2e ;//0x0e;
	  testm[test_x].color2=0x2e ;//0x74;
//	  testm[test_x].tcolor=0    ;//black text
	  testmv[test_x]=testmv[test_x]^1;
	}

	if(testm_strcnt[test_y+1]-1==test_x)
	{
	  if(err_flag==0)
	    butv[test_y+16]=0;
	  test_y++;
	}
      }
      if(test_cnt>12)
      {
	test_cnt=0;
	testm[test_x].tcolor=0;
	test_x++;
	if(test_x>=TEST_NO)
	{
	  test_flag=0;
	  test_x=0;
	  test_y=0;
	  chstr24(400,30,teststr[1],7);
	  chstr24(400,30,teststr[2],2);
	  delay(3000);
	  auto_test=0;
	  goto main_loop;                  //if test ok then goto main
	}
      }
    }
    disp_testm(0);
  }

quit:
  show_color();
  getch();
  closegraph();
  fclose(fp24f);
  fclose(fp16f);
  fclose(fpdoc);
  disable_com2I();
  disable();
  setvect(timerI,old_proc_timerI);
  setvect(com4I,old_proc_com4I);
  setvect(com2I,old_proc_com2I);
  enable();

}

void interrupt new_proc_timerI( ... )
{
  timer_cnt++;
  touch_cnt++;
  test_cnt++;
  sdata_cnt++;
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
	    itx=itemp[1]*256+itemp[2];
	    ity=768-(itemp[3]*256+itemp[4])*768.0/1024.0;
	    if(itemp[0]==64)
	      iflag=1;   //壓下
	    else
	      iflag=2;   //放開
      }
    }
  }
  old_proc_com4I();
}
void interrupt new_proc_com2I( ... )
{
  disable();
  int buf,j;
  int static i;
  unsigned char static meter[300];
  buf=inportb(0x2fd);
  if(buf&0x01)
  {
    buf=inportb(0x2f8);
    i++;
    if(buf==0x02)
      i=0;
    if(i>=256)
      i=0;
    meter[i]=buf;
    if(i==255)
    {
      buf=0;
      if(!com2m_f)
      {
	for(j=0;j<256;j++)
	{
	  com2m[j]=meter[j];
	}
	com2m_f=1;
      }
    }
  }
  outportb(ICR,EOI);
  enable();
}

void puttextxy(int x,int y,char *str,int color)
{
  setcolor(0);
  outtextxy(x+1,y+1,str);
  setcolor(color);
  outtextxy(x,y,str);
}
void puttextxy(int x,int y,char *str,int color,int offset)
{
  setcolor(0);
  outtextxy(x+offset,y+offset,str);
  setcolor(color);
  outtextxy(x,y,str);
}




void show_num( int x,int y,float scal,int num,int fcolor,int bcolor,int solid)
{

  char ch;
  int ft,offsetx,offsety,color;     //尖端突出長度，segment 之間的x、y間距
  ch=disp_trans[num];
  if(scal<=1)
    { ft=0;offsetx=0;offsety=0;}
  else if(scal<=3)
    { ft=1;offsetx=1;offsety=1;}
  else if(scal<=5)
    { ft=2;offsetx=2;offsety=1;}
  else if(scal<=6)
    { ft=3;offsetx=2;offsety=2;}
  else
    { ft=4;offsetx=3;offsety=3;}

//a
  if(ch&1)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(4*scal)+offsetx,y+int(1*scal)))
  {
    setcolor(color);
    moveto(x+2*ft+offsetx,y);
    linerel(int(8*scal)-4*ft, 0);
    linerel(ft,ft);
    linerel(int(-2*scal)+ft,int(2*scal)-ft);
    linerel(int(-4*scal), 0);
    linerel(int(-2*scal)+ft,int(-2*scal)+ft);
    linerel(ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(4*scal)+offsetx,y+int(1*scal),color);
    }
  }

//b
  if(ch&2)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(8*scal)-int(1*scal)+2*offsetx,
    y+int(4*scal)+offsety))
  {
    setcolor(color);
    moveto(x+int(8*scal)-ft+2*offsetx,y+ft+offsety);
    linerel(int(-2*scal)+ft,int(2*scal)-ft);
    linerel(0,int(5*scal));
    linerel(int(2*scal)-ft,int(1*scal)-ft);
    linerel(ft,-ft);
    linerel(0,int(-8*scal)+4*ft);
    linerel(-ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(8*scal)-int(1*scal)+2*offsetx,
      y+int(4*scal)+offsety,color);
    }
  }
//c
  if(ch&4)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(8*scal)-int(1*scal)+2*offsetx,
    y+int(8*scal)+int(4*scal)+3*offsety))
  {
    setcolor(color);
    moveto(x+int(8*scal)-ft+2*offsetx,y+int(8*scal)+ft+3*offsety);
    linerel(int(-2*scal)+ft,int(1*scal)-ft);
    linerel(0,int(5*scal));
    linerel(int(2*scal)-ft,int(2*scal)-ft);
    linerel(ft,-ft);
    linerel(0,int(-8*scal)+4*ft);
    linerel(-ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);

      floodfill(x+int(8*scal)-int(1*scal)+2*offsetx,
      y+int(8*scal)+int(4*scal)+3*offsety,color);
    }
  }
//d

  if(ch&8)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(4*scal)+offsetx,
	      y+int(16*scal)-int(1*scal)+offsety*4))
  {
    setcolor(color);
    moveto(x+ft+offsetx,y+int(16*scal)-ft+offsety*4);
    linerel(int(2*scal)-ft,int(-2*scal)+ft);
    linerel(int(4*scal),0);
    linerel(int(2*scal)-ft,int(2*scal)-ft);
    linerel(-ft,ft);
    linerel(int(-8*scal)+4*ft,0);
    linerel(-ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(4*scal)+offsetx,
	      y+int(16*scal)-int(1*scal)+offsety*4,color);
    }
  }
//e
  if(ch&16)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(1*scal),y+int(8*scal)+int(4*scal)+offsety*3))
  {
    setcolor(color);
    moveto(x+ft,y+int(8*scal)+ft+offsety*3);
    linerel(int(2*scal)-ft,int(1*scal)-ft);
    linerel(0,int(5*scal));
    linerel(int(-2*scal)+ft,int(2*scal)-ft);
    linerel(-ft,-ft);
    linerel(0,int(-8*scal)+4*ft);
    linerel(ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(1*scal),y+int(8*scal)+int(4*scal)+offsety*3,color);
    }
  }
//f
  if(ch&32)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(1*scal),y+int(4*scal)+offsety))
  {
    setcolor(color);
    moveto(x+ft,y+ft+offsety);
    linerel(int(2*scal)-ft,int(2*scal)-ft);
    linerel(0,int(5*scal));
    linerel(int(-2*scal)+ft,int(1*scal)-ft);
    linerel(-ft,-ft);
    linerel(0,int(-8*scal)+4*ft);
    linerel(ft,-ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(1*scal),y+int(4*scal)+offsety,color);
    }
  }
//g
  if(ch&64)
    color=fcolor;
  else
    color=bcolor;
  if(color!=getpixel(x+int(4*scal)+offsetx,y+int(8*scal)+offsety*2))
  {
    ft=1;
    setcolor(color);
    moveto(x+ft+offsetx,y+int(8*scal)-ft+offsety*2);
    linerel(int(2*scal)-ft,int(-1*scal)+ft);
    linerel(int(4*scal), 0);
    linerel(int(2*scal)-ft,int(1*scal)-ft);
    linerel(0,2*ft);
    linerel(int(-2*scal)+ft,int(1*scal)-ft);
    linerel(int(-4*scal), 0);
    linerel(int(-2*scal)+ft,int(-1*scal)+ft);
    linerel(0,-2*ft);
    if(solid)
    {
      setfillstyle(SOLID_FILL,color);
      floodfill(x+int(4*scal)+offsetx,y+int(8*scal)+offsety*2,color);
    }
  }
}


void show_seg(SEGMENT &seg,int x,int y,int valu,int errflag)
{
  int xbuf,ybuf,intv,enufv[10],fcolor,bcolor,pobuf,i;
  int offsetx,offsety;          //基本長寬+補償長度+補償寬度
  int marx=4,mary=3,midx=3;     //數字與邊框的x、y距離和數字間的間距
  int milus_f;           //判定是否為-15V表頭

  milus_f=0;

  if(valu<0)
  {
    if(seg.type!=2)
      valu=0;
    else
    {
      valu=valu * -1;
      milus_f=1;
    }
  }
  seg.locx=x;
  seg.locy=y;
  if(seg.scal<=1)
    { offsetx=0;offsety=0;}
  else if(seg.scal<=3)
    { offsetx=1;offsety=1;}
  else if(seg.scal<=5)
    { offsetx=2;offsety=1;}
  else if(seg.scal<=6)
    { offsetx=2;offsety=2;}
  else
    { offsetx=3;offsety=3;}

  if(seg.point)
    pobuf=int(3*seg.scal);
  else
    pobuf=0;
  if((!seg.first) || (errflag!=seg.errbuf))
  {
    seg.errbuf=errflag;
    seg.first=1;

    if(errflag)
      setfillstyle(SOLID_FILL,seg.ebcolor);
    else
      setfillstyle(SOLID_FILL,seg.bcolor);
    gbar(x+2,y+2,x-2+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	 pobuf+offsetx*seg.byte*2,
	 y-2+int((8*2+mary*2)*seg.scal)+offsety*4);

    setcolor(15);
    setlinestyle(0,0,1);
    seg.wx=int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	   pobuf+offsetx*seg.byte*2;
    seg.wy=int((8*2+mary*2)*seg.scal)+offsety*4;

    rectangle(x,y,x+seg.wx,y+seg.wy);

    setcolor(seg.fmcolor);
    setlinestyle(0,0,1);
    rectangle(x+2,y+2,x+seg.wx-2,y+seg.wy-2);

    seg.numbuf[0]= -1;
    seg.numbuf[1]= -1;
    seg.numbuf[2]= -1;
    seg.numbuf[3]= -1;
    seg.numbuf[4]= -1;
    seg.numbuf[5]= -1;
    seg.numbuf[6]= -1;
    seg.numbuf[7]= -1;
    seg.firstp=0;
  }
  intv=valu;
  if(errflag)
  {
    fcolor=seg.efcolor;
    bcolor=seg.ebcolor;
  }
  else
  {
    fcolor=seg.fcolor;
    bcolor=seg.bcolor;
  }
  xbuf=x+seg.wx;
  xbuf=xbuf-(marx+8)*seg.scal-offsetx*2;
  ybuf=y+mary*seg.scal;

  for(i=0;i<seg.byte;i++)
  {
    enufv[i]=intv%10;
    intv=intv/10;
  }

  for(i=seg.byte-1;i>=0;i--)
  {
    if( i== seg.point)
      break;
    if(enufv[i]!=0 )
      break;
    if(enufv[i]==0 )
      enufv[i]=10;
  }


  for(i=0;i<seg.byte;i++)
  {
    if(seg.type==1)
    {
      if(i==3 && milus_f==1)
	enufv[i]=11;
    }
    if(seg.type==2)
    {
      if(enufv[i]==10 && milus_f==1)
      {
	enufv[i]=11;
	milus_f=0;
      }
    }


    if(seg.numbuf[i] != enufv[i])
    {
      show_num(xbuf,ybuf,seg.scal,enufv[i],fcolor,bcolor,1);
      seg.numbuf[i]=enufv[i];
    }
    if((i+1)==seg.point)
    {
      if(!seg.firstp)
      {
	setfillstyle(SOLID_FILL,fcolor);
	gbar(xbuf-int(midx*seg.scal/2)-pobuf,
	     ybuf+16*seg.scal-pobuf+offsety*4,
	     xbuf-int(midx*seg.scal/2),
	     ybuf+16*seg.scal+offsety*4);
	seg.firstp=1;
      }
      xbuf=xbuf-pobuf;
    }
    xbuf=xbuf-(8+midx)*seg.scal-offsetx*2;

  }
}



void show_tim(SEGMENT &seg,int x,int y,long valu,int errflag)
{
  int xbuf,ybuf,enufv,fcolor,bcolor,pobuf,i;
  int offsetx,offsety;
  int marx=4,mary=3,midx=3;
  long intv;
  if(valu<0)
    valu=0;
  seg.locx=x;
  seg.locy=y;
  if(seg.scal<=1)
    { offsetx=0;offsety=0;}
  else if(seg.scal<=3)
    { offsetx=1;offsety=1;}
  else if(seg.scal<=5)
    { offsetx=2;offsety=1;}
  else if(seg.scal<=6)
    { offsetx=2;offsety=2;}
  else
    { offsetx=3;offsety=3;}

  if(seg.point)
    pobuf=int(3*seg.scal);
  else
    pobuf=0;
  if((!seg.first) || (errflag!=seg.errbuf))
  {
    seg.errbuf=errflag;
    seg.first=1;

    if(errflag==1)
      setfillstyle(SOLID_FILL,seg.ebcolor);
    else
      setfillstyle(SOLID_FILL,seg.bcolor);
    gbar(x+2,y+2,x-2+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	 pobuf+offsetx*seg.byte*2,
	 y-2+int((8*2+mary*2)*seg.scal)+offsety*4);

    setcolor(15);
    setlinestyle(0,0,1);

    seg.wx=int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	   pobuf+offsetx*seg.byte*2;
    seg.wy=int((8*2+mary*2)*seg.scal)+offsety*4;

    rectangle(x,y,x+seg.wx,y+seg.wy);


    setcolor(seg.fmcolor);
    setlinestyle(0,0,1);
    rectangle(x+2,y+2,x+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	      pobuf+offsetx*seg.byte*2-2,
	      y+int((8*2+mary*2)*seg.scal)+offsety*4-2);

    seg.numbuf[0]= -1;
    seg.numbuf[1]= -1;
    seg.numbuf[2]= -1;
    seg.numbuf[3]= -1;
    seg.numbuf[4]= -1;
    seg.numbuf[5]= -1;
    seg.numbuf[6]= -1;
    seg.numbuf[7]= -1;
    seg.firstp=0;
  }
  intv=valu;
  if(errflag==1)
  {
    fcolor=seg.efcolor;
    bcolor=seg.ebcolor;
  }
  else
  {
    fcolor=seg.fcolor;
    bcolor=seg.bcolor;
  }
  xbuf=x+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
       pobuf+offsetx*seg.byte*2;
  xbuf=xbuf-(marx+8)*seg.scal-offsetx*2;
  ybuf=y+mary*seg.scal;
  for(i=0;i<seg.byte;i++)
  {
    enufv=intv%10;
    intv=intv/10;

    if(enufv==0)
    {
	if((i!=0) && (errflag==2)&&(intv==0))
	  enufv=10;
    }
    if(seg.numbuf[i] != enufv)
    {
      show_num(xbuf,ybuf,seg.scal,enufv,fcolor,bcolor,1);
      seg.numbuf[i]=enufv;
    }
    if((i+1)==seg.point)
    {
      if(!seg.firstp)
      {
	setfillstyle(SOLID_FILL,fcolor);
	gbar(xbuf-int(midx*seg.scal/2)-pobuf,
	     ybuf+16*seg.scal-pobuf+offsety*4-5,
	     xbuf-int(midx*seg.scal/2),
	     ybuf+16*seg.scal+offsety*4-5);

	gbar(xbuf-int(midx*seg.scal/2)-pobuf,
	     ybuf+16*seg.scal-pobuf+offsety*4-25,
	     xbuf-int(midx*seg.scal/2),
	     ybuf+16*seg.scal+offsety*4-25);

	seg.firstp=1;
      }
      xbuf=xbuf-pobuf;
    }
    xbuf=xbuf-(8+midx)*seg.scal-offsetx*2;

  }
}

void show_but(BUTTON &but,int x,int y,int statue)
{
  int len,color;
  but.locx=x;
  but.locy=y;
  if(statue!=but.statue)
  {
    but.lcolor=0x11;
    but.statue=statue;

    if(but.statue==2)
    {
      setfillstyle(SOLID_FILL,but.bkcolor);
      gbar(x,y,x+but.hlen,y+but.vlen);
      return;
    }


    setcolor(but.lcolor);
    setlinestyle(0,0,0);
    moveto(x,y);
    linerel(but.hlen,0);
    linerel(0,but.vlen);
    linerel(-but.hlen,0);
    linerel(0,-but.vlen);
    moveto(x+but.offsetx,y+but.offsety);
    linerel(but.hlen-2*but.offsetx,0);
    linerel(0,but.vlen-2*but.offsety);
    linerel(-but.hlen+2*but.offsetx,0);
    linerel(0,-but.vlen+2*but.offsety);

    moveto(x+but.hlen,y);
    linerel(-but.offsetx,but.offsety);
    moveto(x,y+but.vlen);
    linerel(but.offsetx,-but.offsety);


    if(but.statue)
      setfillstyle(SOLID_FILL,but.color1);
    else
      setfillstyle(SOLID_FILL,but.color0);
    floodfill(x+but.offsetx+but.vlen/2,y+but.offsety/2,but.lcolor);

    if(but.statue)
     setfillstyle(SOLID_FILL,but.color2);
    else
      setfillstyle(SOLID_FILL,but.color1);
    floodfill(x+but.hlen/2,y+but.vlen/2,but.lcolor);

    if(but.statue)
      setfillstyle(SOLID_FILL,0);
    else
      setfillstyle(SOLID_FILL,but.color2);

    if(but.type==1)
    {
      if(but.statue)
	setfillstyle(SOLID_FILL,but.color1);
      else
	setfillstyle(SOLID_FILL,but.color0);
    }

    else
    {
      if(but.statue)
	setfillstyle(SOLID_FILL,0);
      else
	setfillstyle(SOLID_FILL,but.color2);
    }

    floodfill(x+but.hlen/2+but.offsetx,y+but.vlen-but.offsety/2,but.lcolor);

    if(but.str_cnt)
    {
      if(but.statue)
	color=7;
      else
	color=but.tcolor;
      setcolor(color);
      settextstyle(0,0,1);
      if(but.str_cnt==1)
      {
	len=strlen(but.str0);
	outtextxy(x+(but.hlen-len*8)/2,y+but.vlen/2-4,but.str0);
      }
      else if(but.str_cnt==2)
      {
	len=strlen(but.str0);
	outtextxy(x+(but.hlen-len*8)/2,y+but.vlen/2-8,but.str0);
	len=strlen(but.str1);
	outtextxy(x+(but.hlen-len*8)/2,y+but.vlen/2+1,but.str1);
      }
      else if(but.str_cnt==3)
      {
	settextstyle(1,0,1);
	if(but.statue)
	{
	  setcolor(15);
	  len=strlen(but.str0);
	  outtextxy(x+(but.hlen-len*11)/2+5,y+but.vlen/2-12,but.str0);
	}
	else
	{
	  setcolor(0);
	  len=strlen(but.str1);
	  outtextxy(x+(but.hlen-len*11)/2+5,y+but.vlen/2-12,but.str1);
	}
	settextstyle(0,0,1);
      }
      else if(but.str_cnt==4)
      {
	len=strlen(but.str0);
	chstr16(x+(but.hlen-len*8)/2,y+but.vlen/2-6,but.str0,color);
      }
      else if(but.str_cnt==5)
      {
	len=strlen(but.str0);
	chstr24(x+(but.hlen-len*12)/2,y+but.vlen/2-12,but.str0,color);
      }
      else if(but.str_cnt==6)
      {
	len=strlen(but.str0);
	chstr16(x+(but.hlen-len*8)/2,y+but.vlen/2-13,but.str0,color);
	len=strlen(but.str1);
	chstr16(x+(but.hlen-len*8)/2,y+but.vlen/2+1,but.str1,color);
      }
      else if(but.str_cnt==7)
      {
	settextstyle(1,0,1);
	if(but.statue)
	{
	  setcolor(0);
	  len=strlen(but.str0);
	  chstr24(x+(but.hlen-len*11)/2,y+but.vlen/2-12,but.str0,color);
	}
	else
	{
	  setcolor(0);
	  len=strlen(but.str1);
	  chstr24(x+(but.hlen-len*11)/2,y+but.vlen/2-12,but.str1,color);
	}
	settextstyle(0,0,1);
	}
    }
  }
}

void putledstr(LED led,int x,int y,char *str,int statue)
{
  int len;
  int color=15;
if(ch_eng==1)
{
  if(statue)
   {
    len=strlen(str);
    chstr16(x-len*8/2,y+led.rad+6,str,7);
    chstr16(x-len*8/2,y+led.rad+5,str,color);
    len=strlen(str+20);     /* next word */
    chstr16(x-len*8/2,y+led.rad+5+18,str+20,7);
    chstr16(x-len*8/2,y+led.rad+5+17,str+20,color);
   }
  else
   {
    len=strlen(str);
    chstr16(x-len*8/2,y-led.rad-16-16,str,7);
    chstr16(x-len*8/2,y-led.rad-16-17,str,color);
    len=strlen(str+20);
    chstr16(x-len*8/2,y-led.rad-15,str+20,7);
    chstr16(x-len*8/2,y-led.rad-16,str+20,color);
   }
  }
else
 {
  if(statue)
   {
    len=strlen(str);
    puttextxy(x-len*8/2,y+led.rad+5,str,color);
    len=strlen(str+20);     /* next word */
    puttextxy(x-len*8/2,y+led.rad+5+10,str+20,color);
   }
  else
   {
    len=strlen(str);
    puttextxy(x-len*8/2,y-led.rad-15-10,str,color);
    len=strlen(str+20);
    puttextxy(x-len*8/2,y-led.rad-15,str+20,color);
   }

  }
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

void show_led(LED &led,int x,int y,int statue)
{
  if(statue!=led.statue)
  {
    setcolor(0);
    setlinestyle(0,0,1);
    led.statue=statue;
    circle(x,y,led.rad);
    if(statue)
      setfillstyle(SOLID_FILL,led.color_on);
    else
      setfillstyle(SOLID_FILL,led.color_off);
    floodfill(x,y,0);

    setcolor(0x11);
    circle(x,y,led.rad-2);
    arc(x,y,250,340,led.rad-4);
    arc(x,y,250,340,led.rad-6);

    setcolor(15);
    arc(x,y,75,155,led.rad-5);
    arc(x,y,80,150,led.rad-6);
  }
}

void show_color()
{
  int i,j,color;
  char str[10];
  setfillstyle(SOLID_FILL,0);
  gbar(0,0,1023,767);
  setcolor(7);
  settextstyle(0,0,1);
  for(i=0;i<16;i++)
  {
    itoa(i,str,16);
    outtextxy(70+i*60,20,str);
    outtextxy(20,60+i*44,str);
  }
  color=0;
  for(i=0;i<16;i++)
    for(j=0;j<16;j++)
    {
      setfillstyle(SOLID_FILL,color);
      gbar(70+j*60-20,60+i*44-15,70+j*60+20,60+i*44+15);
      color++;
    }

}

void init_led()
{
  int i;
  for(i=0;i<14;i++)
  {
    led[i].rad=20;
    led[i].color_on=0x2e;
    led[i].color_off=0xc0;
  }
  for(i=5;i<9;i++)
  {
    led[i].color_on=0x28;
    led[i].color_off=0x70;
  }

  for(i=14;i<38;i++)
  {
    led[i].rad=10;
    led[i].color_on=0x28;
    led[i].color_off=0x0f;
  }
  for(i=0;i<48;i++)
  {
    led[i].statue=-1;
  }
}

void disp_led(int statue)
{
  int x,y,offsetx,i;
  x=60;
  y=420+50;
  offsetx=70;
  if(outputv[22]!=0)    //power not on   0:on
    for(i=0;i<48;i++)
      ledv[i]=0;       // 0:led off     1:led on
/*  if(outputv[12]!=0)   //F/L EN not on
    {
     ledv[20]=0;ledv[32]=0;     //bypass hv low
     ledv[5]=0;
    }
*/
  if(inputv[10]==0)    //filament fault
     ledv[26]=1;
  else
     ledv[26]=0;
  if(outputv[22]==1) ledv[26]=0;

 switch(SIMULATION)
 {
  case 0:
	break;
  case 1:
	ledv[0]=1;
	ledv[1]=1;
	for(i=9;i<14;i++) ledv[i]=1;
	ledv[12]=0;
	break;
  case 2:
	for(i=0;i<4;i++) ledv[i]=1;
	for(i=9;i<14;i++) ledv[i]=1;
	break;
  default:
	for(i=0;i<5;i++) ledv[i]=1;
	for(i=8;i<14;i++) ledv[i]=1;
	break;
 }

  show_led(led[0],x+0*offsetx,y,ledv[0]);
  show_led(led[1],x+1*offsetx,y,ledv[1]);
  show_led(led[2],x+2*offsetx,y,ledv[2]);
  show_led(led[3],x+3*offsetx,y,ledv[3]);
  show_led(led[4],x+4*offsetx,y,ledv[4]);
  if(statue)
  {
    for(i=0;i<5;i++)
      putledstr(led[i],x+i*offsetx,y,ledstr[i*2],1);
    if(ch_eng==1)
      {
       chstr24 (40,385+39,"電源",0);
       chstr24 (40,385+37,"電源",15);
       chstr24 (142,385+39,"高壓",0);
       chstr24 (142,385+37,"高壓",15);
       chstr24 (284,385+39,"脈波",0);
       chstr24 (284,385+37,"脈波",15);
      }
    else
      {
    setcolor(0);
    settextstyle(0,0,2);
    outtextxy(22+2,385+3+40,"POWER");
    outtextxy(132+2,385+3+40,"HVPS");
    outtextxy(250+2,385+3+40,"PULSING");
    setcolor(15);
    outtextxy(22,385+40,"POWER");
    outtextxy(132,385+40,"HVPS");
    outtextxy(250,385+40,"PULSING");
    settextstyle(0,0,1);
      }
  }
  x=715;
  y=420+50;
  offsetx=70;
  show_led(led[5],x+0*offsetx,y,ledv[5]);
  show_led(led[6],x+1*offsetx,y,ledv[6]);
  show_led(led[7],x+2*offsetx,y,ledv[7]);
  show_led(led[8],x+3*offsetx,y,ledv[8]);
  if(statue)
    for(i=0;i<4;i++)
      putledstr(led[i+5],x+i*offsetx,y,ledstr[(i+5)*2],1);

  x=680;
  y=530+30;
  offsetx=70;
  show_led(led[9],x+0*offsetx,y,ledv[9]);
  show_led(led[10],x+1*offsetx,y,ledv[10]);
  show_led(led[11],x+2*offsetx,y,ledv[11]);
  show_led(led[12],x+3*offsetx,y,ledv[12]);
  show_led(led[13],x+4*offsetx,y,ledv[13]);
  if(statue)
    for(i=0;i<5;i++)
      putledstr(led[i+9],x+i*offsetx,y,ledstr[(i+9)*2],1);

  x=60;
  if(txmode==1)
    y=695;
  else
    y=720;
  offsetx=70;
  show_led(led[14],x+0*offsetx,y,ledv[14]);
  show_led(led[15],x+1*offsetx,y,ledv[15]);
  show_led(led[16],x+2*offsetx,y,ledv[16]);
  show_led(led[17],x+3*offsetx,y,ledv[17]);
  show_led(led[18],x+4*offsetx,y,ledv[18]);
  if(statue)
    for(i=0;i<5;i++)
      putledstr(led[i+14],x+i*offsetx,y,ledstr[(i+14)*2],0);

  show_led(led[19],530,y,ledv[19]);
  if(statue)
    putledstr(led[19],530,y,ledstr[19*2],0);
  show_led(led[26],430,y,ledv[26]);
  if(statue)
    putledstr(led[26],430,y,ledstr[26*2],0);

  x=610;
  offsetx=70;
  show_led(led[20],x+0*offsetx,y,ledv[20]);
  show_led(led[21],x+1*offsetx,y,ledv[21]);
  show_led(led[22],x+2*offsetx,y,ledv[22]);
  show_led(led[23],x+3*offsetx,y,ledv[23]);
  show_led(led[24],x+4*offsetx,y,ledv[24]);
  show_led(led[25],x+5*offsetx,y,ledv[25]);
  if(statue)
    for(i=0;i<6;i++)
      putledstr(led[i+20],x+i*offsetx,y,ledstr[(i+20)*2],0);

  if(txmode==1)
  {
    x=60;
    y=720;
    offsetx=70;
    show_led(led[26],x+0*offsetx,y,ledv[26]);
    show_led(led[27],x+1*offsetx,y,ledv[27]);
    show_led(led[28],x+2*offsetx,y,ledv[28]);
    show_led(led[29],x+3*offsetx,y,ledv[29]);
    show_led(led[30],x+4*offsetx,y,ledv[30]);
    show_led(led[31],480,720,ledv[31]);

    x=610;
    y=720;
    offsetx=70;
    show_led(led[32],x+0*offsetx,y,ledv[32]);
    show_led(led[33],x+1*offsetx,y,ledv[33]);
    show_led(led[34],x+2*offsetx,y,ledv[34]);
    show_led(led[35],x+3*offsetx,y,ledv[35]);
    show_led(led[36],x+4*offsetx,y,ledv[36]);
    show_led(led[37],x+5*offsetx,y,ledv[37]);
  }
  if(statue)
  {
    if(ch_eng==1)
     {
      chstr16(150,747," 短撬觸發故障 ",15);
      chstr16(417,747,"  高壓抑制故障",15);
      chstr16(720,747,"   脈波抑制故障",15);
     }
   else
     {
      puttextxy(150,752,"CROWBAR FAULTS",15,1);
      puttextxy(413,752,"HV INHIBIT FAULTS",15,1);
      puttextxy(712,752,"PULSE INHIBIT FAULTS",15,1);
     }
    if(txmode==1)
    {
      puttextxy(25,692,"1",15);
      puttextxy(25,718,"2",15);
    }

    setlinestyle(0,0,1);
    setcolor(0);
    moveto(50,745);
    linerel(0,10);
    linerel(90,0);
    moveto(350,745);
    linerel(0,10);
    linerel(-80,0);

    moveto(398,745);
    linerel(0,10);
    linerel(10,0);
    moveto(562,745);
    linerel(0,10);
    linerel(-10,0);

    moveto(600,745);
    linerel(0,10);
    linerel(106,0);
    moveto(972,745);
    linerel(0,10);
    linerel(-95,0);
  }
}

void disp_but(int statue)
{
  int x,y,i,d;
  y=40;d=55;

  show_but(but[44],905,360-5*d,butv[44]);
  show_but(but[1],905,360-4*d,butv[1]);
  show_but(but[0],905,360-3*d,butv[0]);
  show_but(but[14],905,360-2*d,butv[14]);
  show_but(but[15],905,360-d,butv[15]);
  show_but(but[49],905,360,butv[49]);

  show_but(but[8],390,410+y,butv[8]);
  show_but(but[9],520,410+y,butv[9]);
  show_but(but[10],390,485+y,butv[10]);
  show_but(but[11],520,485+y,butv[11]);
  show_but(but[12],520,560+y,butv[12]);

  show_but(but[2],30,480+y,butv[2]);
  show_but(but[3],30,565+y,butv[3]);
  show_but(but[4],135,480+y,butv[4]);
  show_but(but[5],135,565+y,butv[5]);
  show_but(but[6],275,480+y,butv[6]);
  show_but(but[7],275,565+y,butv[7]);

if(butv[14]==1)
 {
  x=40;
  for(i=24;i<28;i++)
    show_but(but[i],200+(i-24)*65-x,180,butv[i]);
  for(i=28;i<32;i++)
    show_but(but[i],200+(i-28)*65-x,230,butv[i]);
  show_but(but[32],460-x,180,butv[32]);
  show_but(but[43],460-x,230,butv[43]);
}

  if(statue)
  {
    if(ch_eng==1)
    {
      chstr24(398,423,"操作模式",0);
      chstr24(398,421,"操作模式",15);
      chstr24(527,423,"戰備短路",0);
      chstr24(527,421,"戰備短路",15);
    }
    else
    {
      settextstyle(0,0,2);
      puttextxy(415,428,"MODE",15,2);
      puttextxy(512,428,"BAT SHRT",15,2);
      settextstyle(0,0,1);
    }
  }
}

void disp_seg(int statue)       //1:draw for changing or first draw
{
  static segi=0;                //preserves variable value
  int segib;
  int text_color=15;
  int y=10,z=15,i,j,x,dx=580,dy=135;

//delay(500);

  if(statue)
  {
    show_seg(seg[0],10,10,segv[0],segve[0]);            //beam v
    show_seg(seg[1],265,10,segv[1],segve[1]);           //coll v
    show_seg(seg[4],333,270+2*z,segv[4],segve[4]);      //reg v
    show_seg(seg[5],535,10,segv[5],segve[5]);           //hvps v
//    show_seg(seg[8],710,10,segv[8],segve[8]);         //hvps i
    //PSA
    dx=dx-20+20;dy=125;
    show_seg(seg[15],dx,dy+y,segv[15],segve[15]);           //+5V
    show_seg(seg[16],dx,dy+22+2*y,segv[16],segve[16]);      //+15V
    show_seg(seg[17],dx,dy+22*2+3*y,segv[17],segve[17]);    //-15V
    show_seg(seg[18],dx,dy+22*3+4*y,segv[18],segve[18]);    //+25V
    //PSB
    dx=dx+74;
    show_seg(seg[11],dx,dy+y,segv[11],segve[11]);           //+5V
    show_seg(seg[12],dx,dy+22+2*y,segv[12],segve[12]);      //+15V
    show_seg(seg[13],dx,dy+22*2+3*y,segv[13],segve[13]);    //-15V
    show_seg(seg[14],dx,dy+22*3+4*y,segv[14],segve[14]);    //+25V

    dx=770+20;dy=45;
    show_seg(seg[30],dx,dy+y,segv[30],segve[30]);           //A-B
    show_seg(seg[31],dx,dy+22+2*y,segv[31],segve[31]);      //B-C
    show_seg(seg[32],dx,dy+22*2+3*y,segv[32],segve[32]);    //C-A
    dy=170;
    show_seg(seg[33],dx,dy+y,segv[33],segve[33]);           //A
    show_seg(seg[34],dx,dy+22+2*y,segv[34],segve[34]);      //B
    show_seg(seg[35],dx,dy+22*2+3*y,segv[35],segve[35]);    //C

    dx=783+20;dy=13;
    show_seg(seg[36],dx,dy,segv[36],segve[36]);           //DUTY

     dx=140;dy=220;
     setfillstyle(SOLID_FILL,8);    //deep gray
     gbar(765+dx,235-dy,875+dx,265-dy);
     setcolor(0x2b);                //orange
     rectangle(765+dx,235-dy,875+dx,265-dy);
     settextstyle(0,0,2);
     puttextxy(773+dx,244-dy,VERS,15);
     settextstyle(0,0,1);

    if(txmode==1)              //two ways
    {
      show_seg(seg[2],25,245+2*z,segv[2],segve[2]);
      show_seg(seg[3],180,245+2*z,segv[3],segve[3]);
      show_seg(seg[7],556,245+2*z,segv[7],segve[7]);
      show_seg(seg[10],740,245+2*z,segv[10],segve[10]);

      show_seg(seg[6],25,293+2*z,segv[6],segve[6]);
      show_seg(seg[9],180,293+2*z,segv[9],segve[9]);
      show_seg(seg[19],559,293+2*z,segv[19],segve[19]);
      show_seg(seg[20],740,293+2*z,segv[20],segve[20]);
    }
    else           //TXMODE!=1
    {
      i=20;
      show_seg(seg[2],25-12,i+255+2*z,segv[2],segve[2]);
      show_seg(seg[3],180-8,i+255+2*z,segv[3],segve[3]);
      show_seg(seg[7],559-12,i+255+2*z,segv[7],segve[7]);
      show_seg(seg[10],740-12,i+255+2*z,segv[10],segve[10]);
    }

    i=segv[21]/60;
    i=i*100+segv[21]%60;
    show_tim(seg[21],390,550+50,i,segve[21]);
  }
  else           //statue=0
  {
  if(butv[14]==1)
  {
    show_seg(seg[22],PARAMETER_X,PARAMETER_Y,segv_scal[seg_no],segve[22]);
    if(first_p)
    {
      setfillstyle(SOLID_FILL,0x20);        //上半部背景顏色(藍)
      gbar(PARAMETER_X,PARAMETER_Y+55,PARAMETER_X+130,PARAMETER_Y+75);
      if(ch_eng==1)
      {
	chstr16(PARAMETER_X,PARAMETER_Y+55,meter_adj[seg_no],15);
	chstr16(PARAMETER_X+30,PARAMETER_Y-20,"調校參數:",15);
      }
      else
      {
	puttextxy(PARAMETER_X,PARAMETER_Y+55,meter_adj[seg_no],15);
	puttextxy(PARAMETER_X+8,PARAMETER_Y-13,"CAL. PARAMETER:",15);
      }
    }
    first_p=0;
  }
  switch(SIMULATION)
  {
  case 0:
    break;
  case 1:                 // POWER ON
    segv[0]=0;
    segv[1]=0;
    segv[2]=0;
    segv[3]=0;
    segv[4]=0;
    segv[5]=0;
    segv[30]=205;
    segv[31]=205;
    segv[32]=207;
    segv[33]=13;
    segv[34]=13;
    segv[35]=16;
    segv[36]=0;
    break;
  case 2:                 // HV ON
    segv[0]=4057;
    segv[1]=602;
    segv[2]=0;
    segv[3]=0;
    segv[4]=377;
    segv[5]=2782;
    segv[30]=205;
    segv[31]=204;
    segv[32]=206;
    segv[33]=17;
    segv[34]=18;
    segv[35]=21;
    segv[36]=0;
    break;
 case 3:                  //  1%
    segv[0]=4057;
    segv[1]=602;
    segv[2]=161;
    segv[3]=97;
    segv[4]=204;
    segv[5]=2749;
    segv[30]=204;
    segv[31]=204;
    segv[32]=205;
    segv[33]=34;
    segv[34]=35;
    segv[35]=38;
    segv[36]=10;
    break;
 case 4:                  //  2%
    segv[0]=4050;
    segv[1]=599;
    segv[2]=161;
    segv[3]=96;
    segv[4]=200;
    segv[5]=2727;
    segv[30]=204;
    segv[31]=204;
    segv[32]=205;
    segv[33]=34;
    segv[34]=35;
    segv[35]=38;
    segv[36]=20;
    break;
 case 5:                  //  3%
    segv[0]=4047;
    segv[1]=597;
    segv[2]=160;
    segv[3]=100;
    segv[4]=170;
    segv[5]=2707;
    segv[30]=202;
    segv[31]=202;
    segv[32]=204;
    segv[33]=67;
    segv[34]=68;
    segv[35]=72;
    segv[36]=30;
    break;
 case 6:                  //  4%
    segv[0]=4043;
    segv[1]=591;
    segv[2]=157;
    segv[3]=99;
    segv[4]=138;
    segv[5]=2693;
    segv[30]=201;
    segv[31]=201;
    segv[32]=203;
    segv[33]=85;
    segv[34]=85;
    segv[35]=89;
    segv[36]=40;
    break;
 case 7:                  //  5%
    segv[0]=4038;
    segv[1]=588;
    segv[2]=157;
    segv[3]=89;
    segv[4]=80;
    segv[5]=2676;
    segv[30]=200;
    segv[31]=200;
    segv[32]=202;
    segv[33]=102;
    segv[34]=103;
    segv[35]=106;
    segv[36]=50;
    break;
 case 8:                  //  6%
    segv[0]=4008;
    segv[1]=561;
    segv[2]=154;
    segv[3]=85;
    segv[4]=86;
    segv[5]=2659;
    segv[30]=199;
    segv[31]=199;
    segv[32]=200;
    segv[33]=121;
    segv[34]=121;
    segv[35]=125;
    segv[36]=60;
    break;
  }

if(SIMULATION>0)
 {
    segv[7]=310;
    segv[10]=7;
    segv[11]=48;
    segv[12]=144;
    segv[13]=149;
    segv[14]=238;
    segv[15]=48;
    segv[16]=144;
    segv[17]=149;
    segv[18]=238;
    segv[21]=330;
 }
    segi++;
    if(segi>=28)             //要顯示表頭的總數
      segi=0;
    if(txmode==0 && segi>=24)
      segi=0;
    segib=segi_tbl[segi];    //從陣列中決定哪些表頭要顯示
    if(segib==21)
     {
      i=segv[21]/60;
      i=i*100+segv[21]%60;
      show_tim(seg[21],seg[21].locx,seg[21].locy,i,segve[21]);
     }
    else
      show_seg(seg[segib],seg[segib].locx,seg[segib].locy,segv[segib],segve[segib]);
  }

  if(statue)          //statue=1
  {
    if(ch_eng==1)
    {
      chstr24(75,115,"陰極電壓",0);
      chstr24(75,113,"陰極電壓",text_color);
      chstr24(330,115,"集極電壓",0);
      chstr24(330,113,"集極電壓",text_color);
      chstr24(356,352+2*z,"調節器電壓",0);
      chstr24(356,350+2*z,"調節器電壓",text_color);
      chstr24(545,92,"轉換電源電壓",0);
      chstr24(543,90,"轉換電源電壓",text_color);
//      chstr24(720,92,"轉換電源電流",0);
//      chstr24(720,90,"轉換電源電流",text_color);
    }
    else
   {
    settextstyle(0,0,2);
    puttextxy(90+3,110,"BEAM",text_color,2);
    puttextxy(70+3,130,"VOLTAGE",text_color,2);
    puttextxy(345+3,110,"COLL",text_color,2);
    puttextxy(325+3,130,"VOLTAGE",text_color,2);
    puttextxy(400,345+2*z,"REG",text_color,2);
    puttextxy(370,362+2*z,"VOLTAGE",text_color,2);
    puttextxy(528,86,"HV INVERTER",text_color,2);
    puttextxy(566,106,"VOLTAGE",text_color,2);
//    puttextxy(723,80,"HVPS INVERTER",text_color);
//    puttextxy(752,97,"CURRENT",text_color);
   }
    settextstyle(0,0,2);
    puttextxy(240,40+3,"K",text_color,2);
    puttextxy(240,60+3,"V",text_color,2);
    puttextxy(495,40+3,"K",text_color,2);
    puttextxy(495,60+3,"V",text_color,2);
    puttextxy(502,300+2*z,"KV",text_color);
    puttextxy(703,40,"V",text_color);

    settextstyle(1,0,1);
    dx=15;dy=32;x=735;y=60;
    puttextxy(x+dx,y-1,"A-B",text_color);
    puttextxy(x+dx,y+dy-1,"B-C",text_color);
    puttextxy(x+dx,y+2*dy-1,"C-A",text_color);
    dx=137;
    puttextxy(x+dx-5,y,"V",text_color);
    puttextxy(x+dx-5,y+dy,"V",text_color);
    puttextxy(x+dx-5,y+2*dy,"V",text_color);
    dx=30;y=195;
    puttextxy(x+dx+5,y-11,"A",text_color);
    puttextxy(x+dx+5,y+dy-11,"B",text_color);
    puttextxy(x+dx+5,y+2*dy-11,"C",text_color);
    dx=140;
    puttextxy(x+dx-8,y-11,"A",text_color);
    puttextxy(x+dx-8,y+dy-11,"A",text_color);
    puttextxy(x+dx-8,y+2*dy-11,"A",text_color);

    dx=345;dy=135;x=885;y=10;
    puttextxy(x+2-dx,6+dy,"+5V",text_color);
    puttextxy(x-dx-10,28+dy+y,"+15V",text_color);
    puttextxy(x-dx-10,50+dy+2*y,"-15V",text_color);
    puttextxy(x-dx-10,72+dy+3*y,"+25V",text_color);

    if(ch_eng==1)
     {
      chstr16(x+39-dx,96+dy+4*y,"直流電源B",0);
      chstr16(x+39-dx,95+dy+4*y,"直流電源B",text_color);
     }
    else
      puttextxy(x+45-dx,88+dy+4*y,"DC PSA",text_color);

    dx=dx-54;
    if(ch_eng==1)
     {
      chstr16(x+63-dx,96+dy+4*y,"直流電源A",0);
      chstr16(x+63-dx,95+dy+4*y,"直流電源A",text_color);
     }
    else
      puttextxy(x+68-dx,88+dy+4*y,"DC PSB",text_color);

    dx=90;dy=112;
    if(ch_eng==1)
     {
      chstr16(x-dx-3,dy+5*y-4,"三相電壓",0);
      chstr16(x-dx-4,dy+5*y-5,"三相電壓",text_color);
      chstr16(x-dx-3,2*dy+6*y-1,"三相電流",0);
      chstr16(x-dx-4,2*dy+6*y-2,"三相電流",text_color);
      chstr16(x-dx-49,dy-9*y-1,"工作比",0);
      chstr16(x-dx-50,dy-9*y-2,"工作比",15);
      chstr16(x+138-dx,dy-5*y-10,"程式版本",0);
      chstr16(x+137-dx,dy-5*y-11,"程式版本",text_color);
     }
    else
    {
      puttextxy(x-1-dx,dy+4*y-2,"3@AC V",text_color);
      puttextxy(x-1-dx,dy+16*y+2,"3@AC I",text_color);
      puttextxy(x-dx-50,dy-9*y-4,"DUTY",text_color);
      puttextxy(x+130-dx,dy-7*y+4,"VERSION",text_color);
    }
     settextstyle(0,0,1);

    if(txmode==1)
    {
      x=0;y=0;
    }
    else
    {
      x=13;y=-10;
    }

    if(ch_eng==1)
    {
 //     chstr24(565,215+z+y,"螺管電壓",text_color);
 //     chstr24(755,215+z+y,"螺管電流",text_color);
      chstr24(545,357+2*z+y,"真空離子電壓",0);
      chstr24(545,355+2*z+y,"真空離子電壓",text_color);
      chstr24(725,357+2*z+y,"真空離子電流",0);
      chstr24(725,355+2*z+y,"真空離子電流",text_color);
      chstr24(11,357+2*z+y,"峰值陰極電流",0);
      chstr24(11,355+2*z+y,"峰值陰極電流",text_color);
      chstr24(182,357+2*z+y,"峰值體電流",0);
      chstr24(182,355+2*z+y,"峰值體電流",text_color);
     }
  else
     {
  //    puttextxy(567,210+z+y,"SOLENOID",text_color);
  //    puttextxy(570,227+z+y,"VOLTAGE",text_color);

 //     puttextxy(757,210+z+y,"SOLENOID",text_color);
 //     puttextxy(760,227+z+y,"CURRENT",text_color);

      settextstyle(0,0,2);
      puttextxy(560,350+2*z+y,"VAC-ION",text_color);
      puttextxy(560,368+2*z+y,"VOLTAGE",text_color);
      puttextxy(740,350+2*z+y,"VAC-ION",text_color);
      puttextxy(740,368+2*z+y,"CURRENT",text_color);
      puttextxy(8,350+2*z+y,"PEAK BEAM",text_color);
      puttextxy(27,368+2*z+y,"CURRENT",text_color);
      puttextxy(168,350+2*z+y,"PEAK BODY",text_color);
      puttextxy(189,368+2*z+y,"CURRENT",text_color);
     }
  //    puttextxy(667+x,150+z,"V",text_color);
  //    puttextxy(857+x,150+z,"A",text_color);

      settextstyle(0,0,2);
      puttextxy(675+x,296+2*z,"KV",text_color);
      puttextxy(856+x,296+2*z,"uA",text_color);
      puttextxy(140+x,296+2*z,"A",text_color);
      puttextxy(299+x,296+2*z,"A",text_color);

    settextstyle(0,0,1);
    if(txmode==1)
    {
      puttextxy(13,268+2*z,"1",text_color);
      puttextxy(13,313+2*z,"2",text_color);
      puttextxy(168,268+2*z,"1",text_color);
      puttextxy(168,313+2*z,"2",text_color);
//      puttextxy(538,155,"1",text_color);
//      puttextxy(538,200,"2",text_color);
      puttextxy(538,297,"1",text_color);
      puttextxy(538,342,"2",text_color);

//      puttextxy(728,155,"1",text_color);
//      puttextxy(728,200,"2",text_color);

      puttextxy(728,297,"1",text_color);
      puttextxy(728,342,"2",text_color);
    }
  if(ch_eng==1)
   {
    chstr16(415,540+43,"暖機計時",7);
    chstr16(415,540+42,"暖機計時",15);
   }
  else
    puttextxy(397,540+50,"WARMUP TIMER",15);
  }
}

void disp_a101()
{
  int x,y,tmod,k,l;
  union KB key;
  int c0,c1,c2,ci;
  int xx,yy,offsetx,offsety,i,j;
  int enable=1;

  outportb(0x3f8,0x3c);
  delay(10);
  outportb(0x3f8,0x01);

  butv[45]=2;     //can't see
  butv[46]=2;
  butv[47]=2;
  butv[48]=2;

  xx=25;
  yy=20;
  offsetx=125;
  offsety=55;

  setfillstyle(SOLID_FILL,0);
  gbar(0,0,1023,767);        //draw background
  settextstyle(1,0,1);
  if(ch_eng==1)
  {
    chstr24(365,680,"輸入群",15);        //white color text
    chstr24(860,680,"輸出群",15);
  }
  else
  {
    puttextxy(340,680,"INPUT GROUP",15);        //white color text
    puttextxy(825,680,"OUTPUT GROUP",15);
  }
  settextstyle(0,0,1);
  setcolor(15);              //black color
  setlinestyle(0,0,1);       //solid line
  moveto(25,675);
  linerel(0,15);
  linerel(295,0);
  moveto(770,675);
  linerel(0,15);
  linerel(-295,0);
  moveto(777,675);
  linerel(0,15);
  linerel(40,0);
  moveto(1010,675);
  linerel(0,15);
  linerel(-40,0);

  setcolor(0);
  rectangle(24,714,136,756);
  rectangle(321,714,433,756);
  rectangle(619,714,731,756);
  setfillstyle(SOLID_FILL,0x2E);
  gbar(25,715,135,755);                 //draw the 3 indicated lamps
  if(ch_eng==1)
    chstr16(34,730," 正常時燈亮",0);
  else
    outtextxy(36,732,"NORMALLY ON");
  setfillstyle(SOLID_FILL,0x28);
    gbar(322,715,432,755);
  if(ch_eng==1)
    chstr16(330,730," 正常時燈滅",0);
  else
    outtextxy(330,732,"NORMALLY OFF");
  setfillstyle(SOLID_FILL,0x44);
  gbar(620,715,730,755);
  if(ch_eng==1)
    chstr16(643,730,"操作狀態",0);
  else
    outtextxy(641,732,"OPERATION");
  settextstyle(1,0,1);
  if(ch_eng==1)
    chstr24 (28,20,"狀 態:",0x1e);  //near white
  else
  {
    puttextxy(28,20,"STATUS :",0x1e,1);
  }
  setfillstyle(SOLID_FILL,8);    //deep gray
  gbar(110,15,255,50);
  setcolor(0x2b);                //orange
  rectangle(110,15,255,50);

  while(1)
  {
    if(outputv[22]==0)   status_cnt=0;         //power en
    if(outputv[23]==0)   status_cnt=1;         //power on
    if(outputv[20]==0)   status_cnt=2;         //hv rdy
    if(outputv[21]==0)   status_cnt=3;         //hv on
    if(outputv[19]==0)   status_cnt=4;         //pls en
    if(outputv[18]==0)   status_cnt=5;         //pls on
    if(outputv[9]==0)    status_cnt=6;         //rad on

    if(status_cnt!=status_temp)
    {
      status_temp=status_cnt;
      setfillstyle(SOLID_FILL,8);    //deep gray
      gbar(111,16,254,49);
      settextstyle(1,0,1);
      setcolor(0x2b);
      if(ch_eng==1)
      {
	switch(status_cnt)
	{
	  case 0:
	    chstr24 (120,20," 電源關閉",0x2b);
	    break;
	  case 1:
	    chstr24 (120,20," 電源啟動",0x2b);
	    break;
	  case 2:
	    chstr24 (120,20," 高壓預備",0x2b);
	    break;
	  case 3:
	    chstr24 (120,20," 高壓啟動",0x2b);
	    break;
	  case 4:
	    chstr24 (120,20," 脈波致能",0x2b);
	    break;
	  case 5:
	    chstr24 (120,20," 脈波啟動",0x2b);
	    break;
	  case 6:
	    chstr24 (120,20," 輻射啟動",0x2b);
	    break;
	}
      }
      else

      {
	switch(status_cnt)
	{
	  case 0:
	    outtextxy(120,20,"POWER OFF");
	    break;
	  case 1:
	    outtextxy(120,20,"POWER ON");
	    break;
	  case 2:
	    outtextxy(120,20,"HV READY");
	    break;
	  case 3:
	    outtextxy(120,20,"HV ON");
	    break;
	  case 4:
	    outtextxy(120,20,"PULSING EN");
	    break;
	  case 5:
	    outtextxy(120,20,"PULSING ON");
	    break;
	  case 6:
	    outtextxy(120,20,"RADIATION ON");
	    break;
	}
      }
      settextstyle(0,0,1);
    }

    rx232();
    if(rxin[1]==1)
    {
      rxin[1]=0;
      rxinf[1]++;
      if(rxinf[1]%2)
	setcolor(15);
      else
	setcolor(0);
     settextstyle(0,0,1);
     outtextxy(505,730,"RX");
    }
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    if(iflag)
    {
      if(true)
      {
	if(true)
	{
	  x=itx;
	  y=ity;
	  if(iflag==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
	  iflag=0;
	  if((x>but[13].locx) && (x<but[13].locx+but[13].hlen) &&
	       (y>but[13].locy) && (y<but[13].locy+but[13].vlen))
	  {
	    if(tmod)
	      sound(1500);
	    butv[13]=tmod;
	    if(tmod==0)
	      return;
	  }

	  if(passed && enable)
	  {
	    for(i=0;i<66;i++)
	    {
	      if((x>input[i].locx) && (x<input[i].locx+input[i].hlen) &&
		(y>input[i].locy) && (y<input[i].locy+input[i].vlen))
	      {
		if(tmod)
		  sound(1500);
//		inputv[i]=tmod;
		if(tmod==0)
		{
		  input[i].statue=-1;

		  c0=input[i].color0;
		  c1=input[i].color1;
		  c2=input[i].color2;
		  ci=i;

		  input[i].color0=0x0f;             //light
		  input[i].color1=0x4f;             //little blue
		  input[i].color2=0x7f;             //deep blue

		  enable=0;
		  butv[45]=0;
		  butv[46]=0;
		  butv[47]=0;
		  butv[48]=0;
		}
	      }
	    }

	    for(i=0;i<24;i++)
	    {
	      if((x>output[i].locx) && (x<output[i].locx+output[i].hlen) &&
		(y>output[i].locy) && (y<output[i].locy+output[i].vlen))
	      {
		if(tmod)
		  sound(1500);
//		inputv[i]=tmod;
		if(tmod==0)
		{
		  output[i].statue=-1;

		  c0=output[i].color0;
		  c1=output[i].color1;
		  c2=output[i].color2;
		  ci=i+66;

		  output[i].color0=0x0f;             //light
		  output[i].color1=0x4f;             //little blue
		  output[i].color2=0x7f;             //deep blue

		  enable=0;
		  butv[45]=0;
		  butv[46]=0;
		  butv[47]=0;
		  butv[48]=0;
		}
	      }
	    }
	  }
	  if(!enable)
	  {
	    for(i=45;i<=48;i++)
	    {
	      if((x>but[i].locx) && (x<but[i].locx+but[i].hlen) &&
		(y>but[i].locy) && (y<but[i].locy+but[i].vlen))
	      {
		if(tmod)
		  sound(1500);
		butv[i]=tmod;
		if(tmod==0)
		{
		  enable=1;
		  butv[45]=2;
		  butv[46]=2;
		  butv[47]=2;
		  butv[48]=2;
		  if(ci<66)
		  {
		    input[ci].color0=c0;
		    input[ci].color1=c1;
		    input[ci].color2=c2;
		    input[ci].statue=-1;
		    if(i==45)
		      inputf[ci]=3;
		    if(i==46)
		      inputf[ci]=2;
		    if(i==47)
		      inputf[ci]=1;
		    if(i==48)
		      inputf[ci]=0;

		    delay(10);
		    outportb(0x3f8,0x1a);
		    delay(10);
		    outportb(0x3f8,0xab);
		    delay(10);
		    outportb(0x3f8,inputvo_tbl[ci]+24);
		    delay(10);
		    outportb(0x3f8,inputf[ci]);

		  }
		  else
		  {
		    ci=ci-66;
		    output[ci].color0=c0;
		    output[ci].color1=c1;
		    output[ci].color2=c2;
		    output[ci].statue=-1;
		    if(i==45)
		      outputf[ci]=3;
		    if(i==46)
		      outputf[ci]=2;
		    if(i==47)
		      outputf[ci]=1;
		    if(i==48)
		      outputf[ci]=0;
		    delay(10);
		    outportb(0x3f8,0x1a);      //power on
		    delay(10);
		    outportb(0x3f8,0xab);      //power on
		    delay(10);
		    outportb(0x3f8,outputvo_tbl[ci]);      //power on
		    delay(10);
		    outportb(0x3f8,outputf[ci]);      //power on

		  }

		}
	      }
	    }
	  }
	}
      }
    }
    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  return;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case INS:
	  break;
	case F3:
	  return;
      }
    }

if(SIMULATION>0)
  {
    for(i=0;i<24;i++)  outputv[i]=0;
      outputv[4]=1;
      outputv[7]=1;
      outputv[8]=1;
      outputv[14]=1;
      outputv[15]=1;
      outputv[17]=1;
    for(i=0;i<66;i++)  inputv[i]=0;
      inputv[2]=1;
      inputv[8]=1;
      inputv[10]=1;
      inputv[11]=1;
      for(i=36;i<39;i++) inputv[i]=1;
      for(i=42;i<44;i++) inputv[i]=1;
      for(i=48;i<51;i++) inputv[i]=1;
      for(i=54;i<59;i++) inputv[i]=1;
      for(i=60;i<64;i++) inputv[i]=1;
  }

switch(SIMULATION)
{
 case 0:
      break;
 case 1:                   //power on
      outputv[0]=1;
      outputv[9]=1;
      outputv[10]=1;
      outputv[12]=1;
      outputv[18]=1;
      outputv[19]=1;
      outputv[21]=1;

      inputv[14]=1;
      inputv[18]=1;
      inputv[57]=0;
      break;
case 2:                     //hv on
      outputv[9]=1;
      outputv[11]=1;
      outputv[18]=1;

      inputv[14]=1;
      inputv[30]=1;
      break;
default:                   //pulsing on
      outputv[11]=1;
      inputv[30]=1;
      break;
}

    setcolor(0x15);                //near white

    for(j=0;j<11;j++)
    {
      for(i=0;i<6;i++)
      {
	x=xx+i*offsetx;
	y=yy+j*offsety+offsety;
	show_but(input[j*6+i],x,y,inputv[j*6+i]);
	x+=20;
	y-=8;
	if(inputf[j*6+i]!=inputf_buf[j*6+i])
	{
	  settextstyle(0,0,1);
	  inputf_buf[j*6+i]=inputf[j*6+i];
	  setfillstyle(SOLID_FILL,0);    //deep gray
	  gbar(x,y,x+70,y+8);
	  setcolor(0x0f);                //near white
	  x=x+5;
	  if(inputf[j*6+i]==2)
	    outtextxy(x,y,"   ON   ");
	  if(inputf[j*6+i]==1)
	    outtextxy(x,y,"   OFF  ");
	  if(inputf[j*6+i]==0)
	    outtextxy(x,y,"   XOR  ");
	}
      }
    }
    for(j=0;j<12;j++)
      for(i=6;i<8;i++)
    {
      {
	x=xx+i*offsetx;
	y=yy+j*offsety;
	show_but(output[j*2+i-6],x,y,outputv[j*2+i-6]);
	x+=20;
	y-=8;
	if(outputf[j*2+i-6]!=outputf_buf[j*2+i-6])
	{
	  settextstyle(0,0,1);
	  outputf_buf[j*2+i-6]=outputf[j*2+i-6];
	  setfillstyle(SOLID_FILL,0);    //deep gray
	  gbar(x,y,x+70,y+8);
	  setcolor(0x0f);                //near white
	  k=outputf[j*2+i-6];
	  x=x+5;
	  if(k==2)
	    outtextxy(x,y,"   ON   ");
	  if(k==1)
	    outtextxy(x,y,"   OFF  ");
	  if(k==0)
	    outtextxy(x,y,"   XOR  ");
	}
      }
    }
    show_but(but[45],350,10,butv[45]);
    show_but(but[46],430,10,butv[46]);
    show_but(but[47],510,10,butv[47]);
    show_but(but[48],590,10,butv[48]);
    show_but(but[13],830,710,butv[13]);
  }
}

void init_but()
{
  int i;
  smod_f=-1;
  for(i=0;i<50;i++)
  {
    but[i].lcolor=0x10;           //black
    but[i].color0=0x5c;           //light yellow
    but[i].color1=0x0e;           //yellow
    but[i].color2=0x74;           //deep yellow
    but[i].hlen=110;
    but[i].vlen=45;
    but[i].offsetx=10;            //border x
    but[i].offsety=10;            //border y
    but[i].statue=-1;             //init status=-1
    but[i].str_cnt=0;             //no string(no show)
    but[i].tcolor=0;              //color of text
  }
  for(i=24;i<44;i++)
   {
     but[i].hlen=60;
     but[i].vlen=40;
     but[i].color0=0x0f;
     but[i].color1=0x4f;
     but[i].color2=0x7f;
     but[i].str_cnt=1;
     but[i].offsetx=7;
     but[i].offsety=7;
   }

  but[32].hlen=100;but[43].hlen=100;
  strcpy(but[24].str0,"+1000");
  strcpy(but[25].str0,"+100");
  strcpy(but[26].str0,"+10");
  strcpy(but[27].str0,"+1");
  strcpy(but[28].str0,"-1000");
  strcpy(but[29].str0,"-100");
  strcpy(but[30].str0,"-10");
  strcpy(but[31].str0,"-1");

/*if(ch_eng==1)
 {
  strcpy(but[45].str0,"回正常");
  strcpy(but[46].str0,"強迫亮");
  strcpy(but[47].str0,"強迫滅");
  strcpy(but[48].str0,"反相");
  but[45].str_cnt=but[46].str_cnt=but[47].str_cnt=but[48].str_cnt=4;
 }
else
 {
*/
  settextstyle(0,0,1);
  strcpy(but[45].str0,"NORM");
  strcpy(but[46].str0,"ON");
  strcpy(but[47].str0,"OFF");
  strcpy(but[48].str0,"XOR");
  but[45].str_cnt=but[46].str_cnt=but[47].str_cnt=but[48].str_cnt=1;
// }
 for(i=45;i<=48;i++)
  {
    but[i].str_cnt=1;
    but[i].hlen=60;
    but[i].vlen=45;
    but[i].offsetx=4;            //border x
    but[i].offsety=4;            //border y
    but[i].bkcolor=0;            //border y
  }

if (ch_eng==1)
 {
  but[44].str_cnt=but[0].str_cnt=but[1].str_cnt=but[14].str_cnt=but[15].str_cnt=4;
  but[32].str_cnt=but[43].str_cnt=but[49].str_cnt=4;
  strcpy(but[44].str0,"英文顯示");
  strcpy(but[0].str0,"自   測");              //16*16 中文字
  strcpy(but[1].str0,"顯示 A101");
  strcpy(but[14].str0,"表頭調校");
  strcpy(but[15].str0,"準位調校");
  strcpy(but[49].str0,"記錄資料");
  strcpy(but[32].str0,"離開+儲存");
  strcpy(but[43].str0,"離開+不存");
 }
else
 {
  strcpy(but[44].str0,"CHINESE");  
  strcpy(but[0].str0,"SELF TEST");
  strcpy(but[1].str0,"DISP A101");
  strcpy(but[14].str0,"METER CAL");
  strcpy(but[15].str0,"THRESHOLD");
  strcpy(but[15].str1,"VALUE ADJ");
  but[15].str_cnt=2;               //2 strings
  strcpy(but[49].str0,"RECORDS");
  strcpy(but[32].str0,"EXIT+SAVE");
  strcpy(but[43].str0,"EXIT+ABORT");
  but[44].str_cnt=but[0].str_cnt=but[1].str_cnt=but[14].str_cnt=1;
  but[49].str_cnt=but[32].str_cnt=but[43].str_cnt=1;
}

  but[13].color0=0x0f;             //light
  but[13].color1=0x4f;             //little blue
  but[13].color2=0x7f;             //deep blue
  but[13].vlen=50;
 if(ch_eng==1)
  {
   strcpy(but[13].str0,"返 回");
   but[13].str_cnt=4;
  }
 else
  {
   strcpy(but[13].str0,"RETURN");
   but[13].str_cnt=1;
  }

  but[8].hlen=110;
  but[8].vlen=50;              
  but[8].offsetx=1;                //near no border x
  but[8].offsety=1;                //near no border y
  but[8].color0=0x0f;
  but[8].color1=0x2e;              //green
  but[8].color2=0xc0;              //deep green
if(ch_eng==1)
  {
    strcpy(but[8].str0,"遙控");
    strcpy(but[8].str1,"本機");
    but[8].str_cnt=7;
  }
else
  {
    strcpy(but[8].str0,"REMOTE");
    strcpy(but[8].str1,"LOCAL");
    but[8].str_cnt=3;             //string font=3(toggle)
  }

  but[9].hlen=110;
  but[9].vlen=50;
  but[9].str_cnt=3;
  but[9].offsetx=1;
  but[9].offsety=1;
  but[9].color0=0x0f;
  but[9].color1=0x28;              //red
  but[9].color2=0x70;              //deep red
  if(ch_eng==1)
   {
    strcpy(but[9].str0,"關");
    strcpy(but[9].str1,"開");
    but[9].str_cnt=7;
   }
  else
   {
    strcpy(but[9].str0,"OFF");
    strcpy(but[9].str1,"ON");
    but[9].str_cnt=3;
   }
  but[10].hlen=110;
  if(ch_eng==1)
  {
    strcpy(but[10].str0,"導波管");
    strcpy(but[10].str1,"電弧測試");
    but[10].vlen=52;
    but[10].str_cnt=6;              //2 CHINESE world
  }
 else
  {
    strcpy(but[10].str0,"WINDOW");
    strcpy(but[10].str1,"ARC TEST");
    but[10].vlen=50;
    but[10].str_cnt=2;              //2 ENGLISH world
  }

  but[11].hlen=110;
  if(ch_eng==1)
   {
    strcpy(but[11].str0,"行波管");
    strcpy(but[11].str1,"電弧測試");
    but[11].vlen=52;
    but[11].str_cnt=6;              //2 CHINESE world
   }
  else
   {
    strcpy(but[11].str0,"TWT");
    strcpy(but[11].str1,"ARC TEST");
    but[11].vlen=50;
    but[11].str_cnt=2;
   }

  but[12].hlen=110;
  but[12].vlen=50;
  but[12].str_cnt=2;             //2 line strings
  if(ch_eng==1)
   {
    strcpy(but[12].str0,"故障重置");
    but[12].str_cnt=4;
   }
  else
   {
    strcpy(but[12].str0,"FAULT");
    strcpy(but[12].str1,"RESET");
    but[12].str_cnt=2;
   }

  for(i=2;i<7;i+=2)             //TX operation push buttons(ON)
   {
    but[i].hlen=60;
    but[i].vlen=40;
    but[i].str_cnt=1;           //1 line string
    but[i].color0=0x5a;         //light red
    but[i].color1=0x0c;         //rear red
    but[i].color2=0x70;         //deep red
    if(ch_eng==1)
     {
      strcpy(but[i].str0,"開啟");
      but[i].str_cnt=4;
     }
    else
     {
      strcpy(but[i].str0,"ON");
      but[i].str_cnt=1;
     }
   }

  for(i=3;i<8;i+=2)             //TX operation push button(OFF)
  {
    but[i].hlen=60;
    but[i].vlen=40;
    but[i].str_cnt=1;
    but[i].color0=0x1d;        //light gray
    but[i].color1=0x18;        //gray
    but[i].color2=0x14;        //deep gray
    if(ch_eng==1)
     {
      strcpy(but[i].str0,"關閉");
      but[i].str_cnt=4;
     }
    else
    {
     strcpy(but[i].str0,"OFF");
     but[i].str_cnt=1;
    }
  }

  for(i=16;i<23;i++)          //in SELF-TEST page
   {
    but[i].hlen=120;
    but[i].vlen=50;
    but[i].str_cnt=4;         //16*16 CHINESE character
   }

   if(ch_eng==1)
    {
     strcpy(but[16].str0,"直流電源");
     strcpy(but[17].str0,"水冷系統");
     strcpy(but[18].str0,"氣冷系統");
     strcpy(but[19].str0,"門鎖系統");
     strcpy(but[20].str0,"溫度感應");
     strcpy(but[21].str0,"低壓電源");
     strcpy(but[22].str0,"其  他");
    }
   else
    {
     strcpy(but[16].str0,"DC");
     strcpy(but[16].str1,"POWER SUPPLY");
     strcpy(but[17].str0,"WATER");
     strcpy(but[17].str1,"COOLING");
     strcpy(but[18].str0,"AIR");
     strcpy(but[18].str1,"COOLING");
     strcpy(but[19].str0,"DOOR");
     strcpy(but[19].str1,"INTER LOCK");
     strcpy(but[20].str0,"TEMPERATURE");
     strcpy(but[20].str1,"& SENSORS");
     but[16].str_cnt=but[17].str_cnt=but[18].str_cnt=but[19].str_cnt=but[20].str_cnt=2;
     strcpy(but[21].str0,"LVPS");
     strcpy(but[22].str0,"MISCELLANEA");
     but[21].str_cnt=but[22].str_cnt=1; 
    }

  but[23].hlen=120;
  but[23].vlen=45;
  but[23].color0=0x0f;
  but[23].color1=0x4f;             //near blue
  but[23].color2=0x7f;             //deep blue
 if(ch_eng==1)
  {
    strcpy(but[23].str0,"返 回");
    but[23].str_cnt=4;
  }
 else
  {
    strcpy(but[23].str0,"RETURN");
    but[23].str_cnt=1;
  }
}

void init_seg()
{
  int i,j;
  for(i=0;i<TOTAL_SEG;i++)
  {
    seg[i].fcolor=0;              //black
    seg[i].bcolor=0x0b;           //cyan
    seg[i].efcolor=0;
    seg[i].ebcolor=0x27;          //red
    seg[i].scal=2;                //2 time scale
    seg[i].point=2;               //2 point no.
    seg[i].byte=4;                //4 digi no.
    seg[i].solid=1;               //solid segment
    seg[i].fmcolor=0x0;           //out frame(black)
    seg[i].first=0;               //whether first draw(0:yes)
    seg[i].errbuf=0;              //?
    seg[i].type=0;
  }
  seg[22].byte=5;
  seg[22].point=0;
  seg[13].type=2;  //-15
  seg[17].type=2;  //-15
  seg[13].point=1;  //-15
  seg[17].point=1;  //-15

for(i=30;i<51;i++)
  {
   seg[i].scal=1.3;
   seg[i].bcolor=0x0d;
   seg[i].point=0;
  }

  seg[33].point=seg[34].point=seg[35].point=0;
  seg[36].bcolor=0x2d;
  seg[36].byte=3;
  seg[36].point=1;
  seg[37].bcolor=0x2d;
  seg[37].scal=1.3;
  seg[37].byte=6;
  seg[37].point=0;

  seg[52].scal=5;
  seg[0].scal=4;
  seg[1].scal=4;
  seg[4].scal=3;
  seg[5].scal=3;
  seg[8].scal=3;
  seg[9].point=1;
  seg[2].point=1;
  seg[5].point=1;
  seg[8].point=0;
  seg[6].point=1;

  for(j=11;j<19;j++)
  {
    seg[j].scal=1.3;
    seg[j].point=1;
    seg[j].bcolor=0x2b;               //orange
  }

/////////////////////////////

  if(txmode!=1)
  {
    seg[2].scal=2.5;
    seg[3].scal=2.5;
    seg[6].scal=2.5;
    seg[7].scal=2.5;
    seg[9].scal=2.5;
    seg[10].scal=2.5;
  }
}

void init_input()
{
  int i,red_led_no;
  for(i=0;i<66;i++)
  {
    inputf_buf[i]=-1;
    inputf[i]=3;

    input[i].lcolor=0;
    input[i].color0=0x0f;             //upper-left color (near white)
    input[i].color1=0x2e;             //front color (green)
    input[i].color2=0xbf;             //down-right color (deep green)
    input[i].hlen=120;                //hight
    input[i].vlen=40;                 //width
    input[i].offsetx=2;               //border x
    input[i].offsety=2;               //border y
    input[i].statue=-1;               //status
    input[i].type=1;                  //status
    if(ch_eng==1)
      input[i].str_cnt=4;	       //type of string
    else
      input[i].str_cnt=1;

    input[i].tcolor=0;                //color of text
    strcpy(input[i].str0,inputstr[i]);   //assigne the text
  }
  for(i=0;i<RED_LED;i++)
  {
    input[input_red[i]].color0=0x0f;
    input[input_red[i]].color1=0x28;
    input[input_red[i]].color2=0xb8;
  }
  for(i=0;i<14;i++)
  {
    input[input_yellow[i]].color0=0x0f;
    input[input_yellow[i]].color1=0x44;
    input[input_yellow[i]].color2=0xbc;
  }

}

void init_output()
{
  int i;
  for(i=0;i<24;i++)
  {
    outputf_buf[i]=-1;
    outputf[i]=3;

    output[i].lcolor=0;
    output[i].color0=0x0f;
    output[i].color1=0x2e;
    output[i].color2=0xbf;
    output[i].hlen=110;
    output[i].vlen=40;
    output[i].offsetx=2;
    output[i].offsety=2;
    output[i].statue=-1;
    output[i].type=1;
    if(ch_eng==1)
      output[i].str_cnt=4;
    else
      output[i].str_cnt=1;

    output[i].tcolor=0;
    strcpy(output[i].str0,outputstr[i]);
  }
  for(i=0;i<3;i++)
  {
    output[output_red[i]].color0=0x0f;
    output[output_red[i]].color1=0x28;
    output[output_red[i]].color2=0xb8;
  }
  for(i=0;i<6;i++)
  {
    output[output_yellow[i]].color0=0x0f;
    output[output_yellow[i]].color1=0x44;
    output[output_yellow[i]].color2=0xbc;
  }
}

void init_testm()
{

  int i;
  for(i=0;i<TEST_NO;i++)
    testmv[i]=1;
  for(i=0;i<TEST_NO;i++)
  {
    testm[i].lcolor=0;
    testm[i].color0=0x0f;
    testm[i].color1=0x0a;
    testm[i].color2=0xbf;
    testm[i].hlen=120;
    testm[i].vlen=40;
    testm[i].offsetx=4;            //border x
    testm[i].offsety=4;            //boder y
    testm[i].statue=-1;            //???
    if(ch_eng==1)
      testm[i].str_cnt=4;
    else
      testm[i].str_cnt=1;
    testm[i].tcolor=9;             //text color
    strcpy(testm[i].str0,testm_str[i]);
  }
  for(i=0;i<7;i++)
    butv[i+16]=1;                  //top button init status is off
    butv[23]=0;
}

void init_allv()
{
  int i;
  for(i=0;i<48;i++) ledv[i]=0;       //off
  for(i=0;i<40;i++) butv[i]=0;       //on
  for(i=16;i<23;i++) butv[i]=1;      //self_test off
  butv[9]=1;
  for(i=0;i<50;i++) segv[i]=0;
  for(i=0;i<66;i++) inputv[i]=1;     //off
  for(i=0;i<24;i++) outputv[i]=1;    //off
  outputv[22]=0;
}

void disp_testm(int statue)
{
    int x,y,offsetx,offsety,i,j,k;
    if(statue)
    {
    }
    x=60;
    y=150;
    offsetx=130;
    offsety=50;
    for(i=0;i<7;i++)
      show_but(but[i+16],x+i*offsetx,80,butv[i+16]);
    i=6;
    show_but(but[23],x+i*offsetx,20,butv[23]);

    k=0;
    for(j=0;j<7;j++)
    {
      for(i=0;k<testm_strcnt[j+1];i++)
      {
	show_but(testm[k],x+j*offsetx,y+i*offsety,testmv[k]);
	k++;
      }
    }
}

void chprint(int x,int y,unsigned char *buf,int width,int byte,int color)
{
  int mask,i,j,k,l;
  k=0;
  while(k<byte)
  {
    for(j=0;j<width;j++)
    {
      mask=0x80;
      for(i=0;i<8;i++)
      {
	if( *(buf+k) & mask )
	  putpixel(x,y,color);
	x++;
	mask=mask>>1;
      }
      k++;
    }
    y++;
    x=x-width*8;
  }
}

void getdoc_offset()
{
  int x,i=0,flag=0;
  long offset=0;
  fseek(fpdoc,0,0);
  while(1)
  {
    x=fgetc(fpdoc);
    offset++;
    if(x== -1)
      return;
    if(x=='%')
      flag=1;
    if(x== '\n')
    {
      offset++;
      if(flag==1)
      {
	doc_offset[i]=offset;
	i++;
	flag=0;
      }
    }
  }
}



void testprg_doc(int hander,int color)
{
  char str[20];
    chstr24(250,600,teststr[0],color);
    docread(400,600,color,hander+1);     //show the message to repair
}


void docread(int x,int y,int color,int i)
{
  static int imod;
  unsigned char buf[30];
  unsigned char ch_h,ch_l;
  int chx,xbak;
  imod=i;
  if(i==0)
    return;
  xbak=x;
  fseek(fpdoc,doc_offset[i-1],0);
  while(1)
  {
    chx=fgetc(fpdoc);
    if((chx==-1) | (chx=='%'))
      return ;
    if(chx=='\n')
    {
      x=xbak;
      y+=18;
      continue ;
    }
    if(chx<128)
    {
      fseek(fp16f,long(15 * chx),0);
      fread(buf,15,1,fp16f);
      chprint(x,y,buf,1,15,color);
      x+=8;
    }
    else
    {
      ch_h=chx;
      if((ch_h>=0xa4) && (ch_h<=0xc6))
	ch_h=ch_h-0xa4;
      else
	ch_h=0;
      chx=fgetc(fpdoc);
      if((chx==-1) | (chx=='%'))
	return ;
      ch_l=chx;
      if((ch_l>=0x40) && (ch_l<=0x7e))
	ch_l=ch_l-0x40;
      else if(ch_l>=0xa1 && ch_l<=0xfe)
	ch_l=ch_l-98;
      else
	ch_l=0;
      fseek(fp16f,long((ch_h*157L+ch_l)*30L)+1920L,0);
      fread(buf,30,1,fp16f);
      chprint(x,y,buf,2,30,color);
      x+=16;
    }
  }
}

void chstr16(int x,int y,unsigned char *str,int color)
{
  unsigned char buf[30];
  unsigned char ch_h,ch_l;
  while(*str != '\0')
  {
    if(*str<128)
    {
      fseek(fp16f,long(15 * (*str)),0);
      fread(buf,15,1,fp16f);
      chprint(x,y,buf,1,15,color);
      x+=8;
      str++;
    }
    else
    {
      ch_h=*str;
      if((ch_h>=0xa4) && (ch_h<=0xc6))
	ch_h=ch_h-0xa4;
      else
	ch_h=0;
      str++;
      if(*str == '\0')
	return;
      ch_l=*str;
      if((ch_l>=0x40) && (ch_l<=0x7e))
	ch_l=ch_l-0x40;
      else if(ch_l>=0xa1 && ch_l<=0xfe)
	ch_l=ch_l-98;
      else
	ch_l=0;
      str++;
      fseek(fp16f,long((ch_h*157L+ch_l)*30L)+1920L,0);
      fread(buf,30,1,fp16f);
      chprint(x,y,buf,2,30,color);
      x+=16;
    }
  }
}

void chstr16c(int x,int y,unsigned char *str,int color)
{
  unsigned char buf[30];
  unsigned char ch_h,ch_l;
  while(*str != '\0')
  {
    if(*str<128)
    {
      fseek(fp16f,long(15 * (*str)),0);
      fread(buf,15,1,fp16f);
      chprint(x+4,y,buf,1,15,color);
      y+=16;
      str++;
    }
    else
    {
      ch_h=*str;
      if((ch_h>=0xa4) && (ch_h<=0xc6))
	ch_h=ch_h-0xa4;
      else
	ch_h=0;
      str++;
      if(*str == '\0')
	return;
      ch_l=*str;
      if((ch_l>=0x40) && (ch_l<=0x7e))
	ch_l=ch_l-0x40;
      else if(ch_l>=0xa1 && ch_l<=0xfe)
	ch_l=ch_l-98;
      else
	ch_l=0;
      str++;
      fseek(fp16f,long((ch_h*157L+ch_l)*30L)+1920L,0);
      fread(buf,30,1,fp16f);
      chprint(x,y,buf,2,30,color);
      y+=16;
    }
  }
}

void chstr24(int x,int y,unsigned char *str,int color)
{
  unsigned char buf[72];
  unsigned char ch_h,ch_l;
  while(*str != '\0')
  {
    if(*str<128)
    {
      fseek(fp24f,long(48 * (*str)),0);
      fread(buf,48,1,fp24f);
      chprint(x,y,buf,2,48,color);
      x+=16;
      str++;
    }
    else
    {
      ch_h=*str;
      if((ch_h>=0xa4) && (ch_h<=0xc6))
	ch_h=ch_h-0xa4;
      else
	ch_h=0;
      str++;
      if(*str == '\0')
	return;
      ch_l=*str;
      if((ch_l>=0x40) && (ch_l<=0x7e))
	ch_l=ch_l-0x40;
      else if(ch_l>=0xa1 && ch_l<=0xfe)
	ch_l=ch_l-98;
      else
	ch_l=0;
      str++;
      fseek(fp24f,long((ch_h*157L+ch_l)*72L)+6144L,0);
      fread(buf,72,1,fp24f);
      chprint(x,y,buf,3,72,color);
      x+=24;
    }
  }
}

void init_rs232()
{
  outportb(0x3fb,0x80);
  outportb(0x3f8,6);
  outportb(0x3f9,0);
  outportb(0X3fb,0x0b);  //8.n.1

  outportb(0x2fb,0x80);
  outportb(0x2f8,12);
  outportb(0x2f9,0);
  outportb(0X2fb,0x1b);  //8.n.1

}

void enable_com2I()
{
  disable();
  outportb(0x2fc, inportb(0x2fc) | 0x0b);
  outportb(0x2f9,1);
  outportb(IMR,inportb(IMR) & IRQ3);
  enable();

}
void disable_com2I()
{
  disable();
  outportb(IMR,inportb(IMR) | ~IRQ3);
  outportb(0x2f9,0);
  outportb(0X2fc,inportb(0x2fc) & 0xf4);
  enable();
}


void rx232()
{
  int i,j,k,l,buf;
  static int myad[16];
  char str[20];
  unsigned char status,rxdata;
  TEMP temp;
  STEMP stemp;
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
      if(rxdata==0x49)
      {
	rxmod=1;
	rxcnt=0;
      }
      if(rxdata==0x5a)
      {
	rxmod=2;
	rxcnt=0;
      }
      if(rxdata==0x6b)
      {
	rxmod=3;
	rxcnt=0;
      }
      if(rxdata==0x7c)
      {
	rxmod=4;
	rxcnt=0;
      }
      if(rxdata==0x8d)
      {
	rxmod=5;
	rxcnt=0;
      }
      if(rxdata==0x9e)
      {
	rxmod=6;
	rxcnt=0;
      }
      if(rxdata==0xaf)
      {
	rxmod=7;
	rxcnt=0;
      }
    }
    else
    {
      if(rxcnt>=98)
	rxcnt=0;
      rxbuf[rxcnt]=rxdata;
      rxcnt++;
      if(rxcnt==98)
      {
	chksum=0;
	for(i=0;i<96;i++)
	   chksum+=rxbuf[i];
	temp.a[0]=rxbuf[96];
	temp.a[1]=rxbuf[97];
	if(chksum==temp.i)
	{
	  for(i=0;i<24;i++)    //rxbuf[0~2] 24bits assign to output[0~23]
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k+32] & bit_trans[j] )
	      outputv[outputv_tbl[i]]=1;
	    else                              //  ;<<<<<
	      outputv[outputv_tbl[i]]=0;
	  }
	  ledv[ 0]=outputv[23]^1;    //面板燈泡與A101燈號狀態是相反的
	  ledv[ 1]=outputv[20]^1;
	  ledv[ 2]=outputv[21]^1;
	  ledv[ 3]=outputv[19]^1;
	  ledv[ 4]=outputv[18]^1;
	  ledv[ 5]=outputv[15]^1;
	  ledv[ 6]=outputv[14]^1;
	  ledv[ 7]=outputv[ 4]^1;
	  ledv[ 8]=outputv[ 9]^1;
	  ledv[ 9]=outputv[ 6]^1;
	  ledv[10]=outputv[ 2]^1;
	  ledv[11]=outputv[ 3]^1;
	  ledv[12]=outputv[ 0]^1;
	  ledv[13]=outputv[ 5]^1;

	  butv[8]=outputv[16]^0;   //MODE
	  butv[9]=outputv[17]^0;   //BATTLE SHORT

	  rxbuf[4+32]=rxbuf[4+32]^1;

	  for(i=0;i<68;i++)    //rxbuf[3~11] 66bits assign to input[0~65]
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k+3+32] & bit_trans[j] )
	      inputv[inputv_tbl[i]]=1;
	    else
	      inputv[inputv_tbl[i]]=0;
	  }
	  if(rxbuf[63] & 1)               //A101 manul set
	  {
	    if(smod_f!=0)
	    {
	      smod_f=1;
	      but[1].lcolor=0x10;           //black
	      but[1].color0=0x58;           //light red
	      but[1].color1=0x40;           //red
	      but[1].color2=0x70;           //deep red
	      but[1].statue=-1;             //init status=-1
	    }
	  }
	  else
	  {
	    if(smod_f!=0)
	    {
	      smod_f=0;
	      but[1].lcolor=0x10;           //black
	      but[1].color0=0x5c;           //light yellow
	      but[1].color1=0x0e;           //yellow
	      but[1].color2=0x74;           //deep yellow
	      but[1].statue=-1;             //init status=-1
	    }
	  }

	  for(i=0;i<16;i++)        //rxbuf[12~13] 12bits assign to ledv[14~25]
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k+12+32] & bit_trans[j] )
	      ledv[ledv_tbl[i]]=1;
	    else
	      ledv[ledv_tbl[i]]=0;
	  }

	  for(i=0;i<16;i++)
	  {
	    temp.a[0]=rxbuf[0+i*2];
	    temp.a[1]=rxbuf[1+i*2];
	    buf=myad[i]-temp.i;
	    if(buf>1 || buf< -1)
	      myad[i]=temp.i;
	  }

	  for(i=0;i<11;i++)
	  {
	    segv_buf[i]=myad[i];
	  }

	  segv_buf[19]=myad[11];
	  segv_buf[20]=myad[12];


	  chksave();

	  if(rxmod==0)
	  {
	    for(i=0;i<8;i++)
	    {
	      temp.a[0]=rxbuf[64+i*2];
	      temp.a[1]=rxbuf[65+i*2];
	      segv_buf[i+11]=temp.i;
	    }
	    rxin[0]=1;
	  }
	  if(rxmod==1)
	  {
	    for(j=0;j<3;j++)
	      for(i=0;i<8;i++)
	    {
	      k=(rxbuf[64+j*2]   >> i) & 1 ;
	      l=(rxbuf[64+j*2+1] >> i) & 1 ;
	      outputf[outputv_tbl[j*8+i]]=l*2+k;
	    }

	    for(j=0;j<9;j++)
	      for(i=0;i<8;i++)
	    {
	      k=(rxbuf[70+j*2]   >> i) & 1 ;
	      l=(rxbuf[70+j*2+1] >> i) & 1 ;
	      inputf[inputv_tbl[j*8+i]]=l*2+k;
	    }
	    rxin[1]=1;
	  }

	  if(rxmod==2)
	  {
	    for(i=0;i<16;i++)
	    {
	      stemp.a[0]=rxbuf[64+i*2];
	      stemp.a[1]=rxbuf[65+i*2];
	      a109_v[i]=(stemp.i-2048)*1000l/2048;
	    }
	    rxin[2]=1;
	  }
	  if(rxmod==3)
	  {
	    for(i=0;i<16;i++)
	    {
	      stemp.a[0]=rxbuf[64+i*2];
	      stemp.a[1]=rxbuf[65+i*2];
	      a109_v[i+16]=(stemp.i-2048)*1000l/2048;
	    }
	    rxin[3]=1;
	  }
	  if(rxmod==4)
	  {
	    for(i=0;i<16;i++)
	    {
	      temp.a[0]=rxbuf[64+i*2];
	      temp.a[1]=rxbuf[65+i*2];
	      a109_v[i+32]=temp.i;
	    }
	    rxin[4]=1;
	  }

	  if(rxmod==5)
	  {
	    for(i=0;i<16;i++)
	    {
	      stemp.a[0]=rxbuf[64+i*2];
	      stemp.a[1]=rxbuf[65+i*2] ;
	      a109_s[i]=(stemp.i-2048)*1000l/2048;
	    }
	    rxin[5]=1;
	  }
	  if(rxmod==6)
	  {
	    for(i=0;i<16;i++)
	    {
	      stemp.a[0]=rxbuf[64+i*2];
	      stemp.a[1]=rxbuf[65+i*2];
	      a109_s[i+16]=(stemp.i-2048)*1000l/2048;
	    }
	    rxin[6]=1;
	  }
	  if(rxmod==7)
	  {
	    for(i=0;i<16;i++)
	    {
	      temp.a[0]=rxbuf[64+i*2];
	      temp.a[1]=rxbuf[65+i*2];
	      a109_s[i+32]=temp.i;
	    }
	    rxin[7]=1;
	  }

	  temp.a[0]=rxbuf[32+14];
	  temp.a[1]=rxbuf[32+15];
	  if(temp.i<350)
	    segv[21]=temp.i;        //warm_time

     if(outputv[9]==0)              //radiation on
      {
       jong=jong+1;
       if(jong % DISP_TIM==0)
	{
	  jong=0;
	  for(i=0;i<11;i++)
	  {
	    buf=segv_buf[i]-2048;
	    segv[i]=long(buf)*segv_scal[i]/2048L+segv_offset[i];
	    if((segv[i]<segv_local[2*i]) || (segv[i]>segv_local[2*i+1]))
	      segve[i]=1;
	    else
	      segve[i]=0;
	    if(i==3 && segv[i]<30)
	      segv[i]=0;
	    if(outputv[22]==1)
	      segve[i]=0;                   //not power on
	  }
	}
      }
     else
      {
	  for(i=0;i<11;i++)
	  {
	    buf=segv_buf[i]-2048;
	    segv[i]=long(buf)*segv_scal[i]/2048L+segv_offset[i];
	    if((segv[i]<segv_local[2*i]) || (segv[i]>segv_local[2*i+1]))
	      segve[i]=1;
	    else
	      segve[i]=0;
	    if(i==3 && segv[i]<30)
	      segv[i]=0;
	    if(outputv[22]==1)
	      segve[i]=0;                   //not power on
	  }
       }

	  for(i=11;i<19;i++)
	  {
	    buf=segv_buf[i]-2048;
	    buf=long(buf)*segv_scal[i]/2048L+segv_offset[i];
	    if (buf<300) segv[i]=buf;
	    if((segv[i]<segv_local[2*i]) || (segv[i]>segv_local[2*i+1]))
	      segve[i]=1;
	    else
	      segve[i]=0;
	    if(outputv[22]==1)
	      segve[i]=0;                             //not power on
	  }

	  if(segv[0]>3900) delnoise=0;
	  if(segv[0]<10) delnoise=1;
	  if(outputv[21]==1 && delnoise==1)
	  {
	    segv[0]=0;          //not hv on del noise
	    segv[1]=0;
	  }
	  if(segv[2]>120) delnoise1=0;
	  if(segv[2]<1) delnoise1=1;
	  if(outputv[16]==0 && outputv[18]==1 && delnoise1==1)
	  {
//	    segv[2]=0;         //local & not pusing on
//	    segv[3]=0;
	  }
	  if(outputv[16]==1 && outputv[9]==1 && delnoise1==1)
	  {
//	    segv[2]=0;         //remote & not radiation on
//	    segv[3]=0;
	  }

	  if(outputv[21]==1)
	  {
	    segve[0]=0;          //not hv on
	    segve[1]=0;
	    segve[2]=0;
	    segve[3]=0;
	    segve[4]=0;
	    segve[5]=0;
	    segve[8]=0;
	    segv[4]=0;
	 }
	  if(outputv[18]==1)
	  {
	    segve[2]=0;          //not hv on
	    segve[3]=0;
	  }
///////////////    A101 TO SELF_TEST   /////////////////////////////////
	  testmvb[0]=inputv[19];  //+5V PSB
	  testmvb[1]=inputv[26];  //-15V PSB
	  testmvb[2]=inputv[12];  //+25V PSB
	  testmvb[3]=inputv[13];  //+15V PSB
	  testmvb[4]=inputv[31];  //+5V PSA
	  testmvb[5]=inputv[32];  //-15V PSA
	  testmvb[6]=inputv[24];  //+25V PSA
	  testmvb[7]=inputv[25];  //+15V PSA

	  if (txmode==0)          //ATBM
	  {
	    testmvb[8]=inputv[46];
	    testmvb[9]=inputv[47];
	    testmvb[10]=inputv[39];
	    testmvb[11]=inputv[40];
	    testmvb[12]=inputv[41];
	    testmvb[13]=inputv[33];
	    testmvb[14]=inputv[34];

	    testmvb[15]=inputv[27];
	    testmvb[16]=inputv[28];
	    testmvb[17]=inputv[29];
	    testmvb[18]=inputv[21];

	    testmvb[19]=inputv[22];
	    testmvb[20]=inputv[23];
	    testmvb[21]=inputv[15];
	    testmvb[22]=inputv[16];

	    testmvb[23]=inputv[51];
	    testmvb[24]=inputv[52];
	    testmvb[25]=inputv[53];
	    testmvb[26]=inputv[45];
	    testmvb[27]=inputv[35];

	    testmvb[28]=inputv[9];
	    testmvb[29]=inputv[10];
	    testmvb[30]=inputv[11];
	    testmvb[31]=inputv[5];
	    testmvb[32]=inputv[65];

	    testmvb[33]=inputv[20];
	    testmvb[34]=inputv[3];
	    testmvb[35]=inputv[59];
	    testmvb[36]=inputv[17];
	    testmvb[37]=inputv[4];
	    testmvb[38]=outputv[6];
	  }
	  else if (txmode==1)     //TX
	  {
	    testmvb[4]=inputv[46];
	    testmvb[5]=inputv[47];
	    testmvb[6]=inputv[39];
	    testmvb[7]=inputv[40];
	    testmvb[8]=inputv[41];
	    testmvb[9]=inputv[33];

	    testmvb[10]=inputv[27];
	    testmvb[11]=inputv[28];
	    testmvb[12]=inputv[29];
	    testmvb[13]=inputv[21];

	    testmvb[14]=inputv[22];
	    testmvb[15]=inputv[23];
	    testmvb[16]=inputv[15];

	    testmvb[17]=inputv[51];
	    testmvb[18]=inputv[52];
	    testmvb[19]=inputv[53];
	    testmvb[20]=inputv[45];

	    testmvb[21]=inputv[17];
	    testmvb[22]=inputv[9];
	    testmvb[23]=inputv[10];
	    testmvb[24]=inputv[11];
	    testmvb[25]=inputv[4];
	    testmvb[26]=inputv[5];
	    testmvb[27]=inputv[64];
	    testmvb[28]=inputv[65];

	    testmvb[29]=inputv[19];
	    testmvb[30]=inputv[20];
	    testmvb[31]=inputv[3];
	    testmvb[32]=inputv[59];
	    testmvb[33]=inputv[34];
	  }
	  else      //ESE
	  {
	    testmvb[4]=inputv[46];
	    testmvb[5]=inputv[39];
	    testmvb[6]=inputv[40];
	    testmvb[7]=inputv[41];
	    testmvb[8]=inputv[33];

	    testmvb[9]=inputv[27];
	    testmvb[10]=inputv[29];
	    testmvb[11]=inputv[21];

	    testmvb[12]=inputv[22];
	    testmvb[13]=inputv[23];
	    testmvb[14]=inputv[15];

	    testmvb[15]=inputv[51];
	    testmvb[16]=inputv[52];
	    testmvb[17]=inputv[53];
	    testmvb[18]=inputv[45];

	    testmvb[19]=inputv[9];
	    testmvb[20]=inputv[11];
	    testmvb[21]=inputv[5];
	    testmvb[22]=inputv[65];

	    testmvb[23]=inputv[20];
	    testmvb[24]=inputv[3];
	    testmvb[25]=inputv[59];
	    testmvb[26]=inputv[34];
	  }
	}
      }
    }
  }
}

void read_segscal()
{
int i;
fpscal=fopen("seg_scal.txt","r");
  if(fpscal==NULL)
  {
    printf("\n\n    cannot open seg_scal.txt ");
    getch();
    exit(0);
  }
  for(i=0;i<24;i++)
     fscanf(fpscal,"%d",&segv_scal[i]);
  fclose(fpscal);
}

void write_segscal()
{
int i;
fpscal=fopen("seg_scal.txt","w");
for(i=0;i<24;i++)
 fprintf(fpscal,"%d\n",segv_scal[i]);
fclose(fpscal);
}


long password(int xx,int yy,char *str,int point)
{
  int i,xw,yw,key,marx,mary,x,y;
  void *buff;
  long size,val=0;
  BUTTON pbut[12];
  SEGMENT pseg;
  pseg.fcolor=0;              //black
  pseg.bcolor=0x0b;           //cyan

  pseg.efcolor=0;
  pseg.ebcolor=0x27;          //red
  pseg.scal=3;                //2 time scale
  pseg.point=point;               //2 point no.
  pseg.byte=8;                //4 digi no.
  pseg.solid=1;               //solid segment
  pseg.fmcolor=0x0;           //out frame(black)
  pseg.first=0;               //whether first draw(0:yes)
  pseg.errbuf=0;              //?

  for(i=0;i<12;i++)
  {
    pbut[i].lcolor=0x10;           //black

    pbut[i].color0=0x5c;           //light yellow
    pbut[i].color1=0x0e;           //yellow
    pbut[i].color2=0x74;           //deep yellow
    pbut[i].hlen=80;
    pbut[i].vlen=45;
    pbut[i].offsetx=10;            //border x
    pbut[i].offsety=10;            //border y
    pbut[i].statue=-1;             //init status=-1
    pbut[i].str_cnt=1;             //no string(no show)
    pbut[i].tcolor=0;              //color of text
  }
  strcpy(pbut[0].str0,"0");
  strcpy(pbut[1].str0,"1");
  strcpy(pbut[2].str0,"2");
  strcpy(pbut[3].str0,"3");
  strcpy(pbut[4].str0,"4");
  strcpy(pbut[5].str0,"5");
  strcpy(pbut[6].str0,"6");
  strcpy(pbut[7].str0,"7");
  strcpy(pbut[8].str0,"8");
  strcpy(pbut[9].str0,"9");
if(ch_eng==1)
 {
  strcpy(pbut[10].str0,"清除");
  strcpy(pbut[11].str0,"輸入");
  pbut[10].str_cnt=pbut[11].str_cnt=4;
 }
else
 {
  strcpy(pbut[10].str0,"Clear");
  strcpy(pbut[11].str0,"Enter");
  pbut[10].str_cnt=pbut[11].str_cnt=1;
 }
  setfillstyle(SOLID_FILL,1);
  xw=100,yw=65;
  gbar(xx,yy,xx+390,yy+400);        //draw background
  setcolor(15);
  rectangle(xx,yy,xx+390,yy+400);
if(ch_eng==1)
  chstr24(xx+50,yy+10,"請輸入密碼:",15);
else
 {
  settextstyle(1,0,1);
  puttextxy(xx+50,yy+10,"INPUT PASSWORD:",15);        //white color text
 }
//  show_tim(pseg,344,200,val,0);
  marx=55;mary=130;

  show_but(pbut[1],xx+xw*0+marx,yy+yw*0+mary,0);
  show_but(pbut[2],xx+xw*1+marx,yy+yw*0+mary,0);
  show_but(pbut[3],xx+xw*2+marx,yy+yw*0+mary,0);
  show_but(pbut[4],xx+xw*0+marx,yy+yw*1+mary,0);
  show_but(pbut[5],xx+xw*1+marx,yy+yw*1+mary,0);
  show_but(pbut[6],xx+xw*2+marx,yy+yw*1+mary,0);
  show_but(pbut[7],xx+xw*0+marx,yy+yw*2+mary,0);
  show_but(pbut[8],xx+xw*1+marx,yy+yw*2+mary,0);
  show_but(pbut[9],xx+xw*2+marx,yy+yw*2+mary,0);
  show_but(pbut[10],xx+xw*0+marx,yy+yw*3+mary,0);
  show_but(pbut[0],xx+xw*1+marx,yy+yw*3+mary,0);
  show_but(pbut[11],xx+xw*2+marx,yy+yw*3+mary,0);
  val=0;

  while(1)                             //無限迴圈
  {
    show_tim(pseg,xx+50,yy+40,val,2);
    if(iflag) //0x01                  //若第一個位元為1,則表有效資料進入
    {
      touch_cnt=0;                            //begin to count
      push_cnt++;
      x=itx;
      y=ity;
      if(iflag==1)          //touch
      {
	key=1;
      }
      else
      {
	nosound();
	key=0;
      }
      iflag=0;
      {
	for(i=0;i<12;i++)
	{
	  if((x>pbut[i].locx) && (x<pbut[i].locx+pbut[i].hlen) &&   //meter adj
	    (y>pbut[i].locy) && (y<pbut[i].locy+pbut[1].vlen))
	  {
	    if(key==1)
	      sound(1500);   //disable; beep to warning
	    else
	    {
	      if(i<10)
	      {
		val=val*10+i;
		if(val>=100000000)
		{
		  val=i;
		}
	      }
	      if(i==10)
		val=0;
	      if(i==11)
	      {
	       return val;
	      }
	    }
	  }
	}
      }
    }
  }
}

int inputbar(int xx,int yy,int val,int point)
{
  int i,xw,yw,key,marx,mary,x,y,vbuf;
  void *buff;
  long size;
  BUTTON pbut[9];
  SEGMENT pseg;
  vbuf=val;
  pseg.fcolor=0;              //black
  pseg.bcolor=0x0b;           //cyan

  pseg.efcolor=0;
  pseg.ebcolor=0x27;          //red
  pseg.scal=4;                //2 time scale
  pseg.point=point;               //2 point no.
  pseg.byte=4;                //4 digi no.
  pseg.solid=1;               //solid segment
  pseg.fmcolor=0x0;           //out frame(black)
  pseg.first=0;               //whether first draw(0:yes)
  pseg.errbuf=0;              //?
  pseg.type=2;                //?

  for(i=0;i<9;i++)
  {
    pbut[i].lcolor=0x10;           //black

    pbut[i].color0=0x5c;           //light yellow
    pbut[i].color1=0x0e;           //yellow
    pbut[i].color2=0x74;           //deep yellow
    pbut[i].hlen=80;
    pbut[i].vlen=45;
    pbut[i].offsetx=10;            //border x
    pbut[i].offsety=10;            //border y
    pbut[i].statue=-1;             //init status=-1
    pbut[i].str_cnt=1;             //no string(no show)
    pbut[i].tcolor=0;              //color of text
  }
  strcpy(pbut[0].str0,"+1");
  strcpy(pbut[1].str0,"+0.1");
  strcpy(pbut[2].str0,"+0.01");
  strcpy(pbut[3].str0,"-1");
  strcpy(pbut[4].str0,"-0.1");
  strcpy(pbut[5].str0,"-0.01");
  strcpy(pbut[6].str0,"+/-");
if(ch_eng==1)
 {
  strcpy(pbut[7].str0,"離開");
  strcpy(pbut[8].str0,"輸入");
  pbut[7].str_cnt=pbut[8].str_cnt=4; 
 }
else
 {
  strcpy(pbut[7].str0,"Esc");
  strcpy(pbut[8].str0,"Enter");
  pbut[7].str_cnt=pbut[8].str_cnt=1; 
}
  setfillstyle(SOLID_FILL,1);
  xw=100,yw=65;
  gbar(xx,yy,xx+320,yy+320);        //draw background
  setcolor(15);
  rectangle(xx,yy,xx+320,yy+320);
//  settextstyle(1,0,1);
//  show_tim(pseg,344,200,val,0);
  marx=20;mary=130;
  show_but(pbut[0],xx+xw*0+marx,yy+yw*0+mary,0);
  show_but(pbut[1],xx+xw*1+marx,yy+yw*0+mary,0);
  show_but(pbut[2],xx+xw*2+marx,yy+yw*0+mary,0);
  show_but(pbut[3],xx+xw*0+marx,yy+yw*1+mary,0);
  show_but(pbut[4],xx+xw*1+marx,yy+yw*1+mary,0);
  show_but(pbut[5],xx+xw*2+marx,yy+yw*1+mary,0);
  show_but(pbut[6],xx+xw*0+marx,yy+yw*2+mary,0);
  show_but(pbut[7],xx+xw*1+marx,yy+yw*2+mary,0);
  show_but(pbut[8],xx+xw*2+marx,yy+yw*2+mary,0);

  while(1)                             //無限迴圈
  {
    show_seg(pseg,xx+45,yy+20,vbuf,0);
    if(iflag) //0x01                  //若第一個位元為1,則表有效資料進入
    {
      touch_cnt=0;                            //begin to count
      push_cnt++;
      x=itx;
      y=ity;
      if(iflag==1)          //touch
      {
	key=1;
      }
      else
      {
	nosound();
	key=0;
      }
      iflag=0;
      {
	for(i=0;i<9;i++)
	{
	  if((x>pbut[i].locx) && (x<pbut[i].locx+pbut[i].hlen) &&   //meter adj
	    (y>pbut[i].locy) && (y<pbut[i].locy+pbut[1].vlen))
	  {
	    if(key==1)
	      sound(1500);   //disable; beep to warning
	    else
	    {
	      if(i==0)
		vbuf+=100;
	      if(i==1)
		vbuf+=10;
	      if(i==2)
		vbuf+=1;
	      if(i==3)
		vbuf-=100;
	      if(i==4)
		vbuf-=10;
	      if(i==5)
		vbuf-=1;
	      if(i==6)
		vbuf=vbuf* -1;
	      if(i==7)
	      {
//		putimage(xx,yy,buff,COPY_PUT);
//		free( buff);
		return val;
	      }


	      if(i==8)
	      {
//		putimage(xx,yy,buff,COPY_PUT);
//		free( buff);
		return vbuf;
	      }
	    }
	  }
	}
      }
    }
  }
}
int inputbar5(int xx,int yy,int val,int point)
{
  int i,xw,yw,key,marx,mary,x,y;
  void *buff;
  long size;
  long vbuf;
  BUTTON pbut[13];
  SEGMENT pseg;
  vbuf=val;
  pseg.fcolor=0;              //black
  pseg.bcolor=0x0b;           //cyan

  pseg.efcolor=0;
  pseg.ebcolor=0x27;          //red
  pseg.scal=4;                //2 time scale
  pseg.point=point;               //2 point no.
  pseg.byte=5;                //4 digi no.
  pseg.solid=1;               //solid segment
  pseg.fmcolor=0x0;           //out frame(black)
  pseg.first=0;               //whether first draw(0:yes)
  pseg.errbuf=0;              //?
  pseg.type=2;              //?

  for(i=0;i<13;i++)
  {
    pbut[i].lcolor=0x10;           //black

    pbut[i].color0=0x5c;           //light yellow
    pbut[i].color1=0x0e;           //yellow
    pbut[i].color2=0x74;           //deep yellow
    pbut[i].hlen=80;
    pbut[i].vlen=45;
    pbut[i].offsetx=10;            //border x
    pbut[i].offsety=10;            //border y
    pbut[i].statue=-1;             //init status=-1

    pbut[i].str_cnt=1;             //no string(no show)
    pbut[i].tcolor=0;              //color of text
  }
  strcpy(pbut[0].str0,"+10000");
  strcpy(pbut[1].str0,"+1000");
  strcpy(pbut[2].str0,"+100");
  strcpy(pbut[3].str0,"+10");
  strcpy(pbut[4].str0,"+1");
  strcpy(pbut[5].str0,"-10000");
  strcpy(pbut[6].str0,"-1000");
  strcpy(pbut[7].str0,"-100");
  strcpy(pbut[8].str0,"-10");
  strcpy(pbut[9].str0,"-1");
  strcpy(pbut[10].str0,"+/-");
if(ch_eng==1)
 {  
  strcpy(pbut[11].str0,"離開");
  strcpy(pbut[12].str0,"輸入");
  pbut[11].str_cnt=pbut[12].str_cnt=4; 
 }
else
 {  
  strcpy(pbut[11].str0,"Esc");
  strcpy(pbut[12].str0,"Enter");
  pbut[11].str_cnt=pbut[12].str_cnt=1; 
 }

  setfillstyle(SOLID_FILL,1);
  xw=100,yw=65;
  gbar(xx,yy,xx+520,yy+320);        //draw background
  setcolor(15);
  rectangle(xx,yy,xx+520,yy+320);

//  settextstyle(1,0,1);
//  show_tim(pseg,344,200,val,0);
  marx=20;mary=130;
  show_but(pbut[0],xx+xw*0+marx,yy+yw*0+mary,0);
  show_but(pbut[1],xx+xw*1+marx,yy+yw*0+mary,0);
  show_but(pbut[2],xx+xw*2+marx,yy+yw*0+mary,0);
  show_but(pbut[3],xx+xw*3+marx,yy+yw*0+mary,0);
  show_but(pbut[4],xx+xw*4+marx,yy+yw*0+mary,0);

  show_but(pbut[5],xx+xw*0+marx,yy+yw*1+mary,0);
  show_but(pbut[6],xx+xw*1+marx,yy+yw*1+mary,0);
  show_but(pbut[7],xx+xw*2+marx,yy+yw*1+mary,0);
  show_but(pbut[8],xx+xw*3+marx,yy+yw*1+mary,0);
  show_but(pbut[9],xx+xw*4+marx,yy+yw*1+mary,0);

  show_but(pbut[10],xx+xw*1+marx,yy+yw*2+mary,0);
  show_but(pbut[11],xx+xw*2+marx,yy+yw*2+mary,0);
  show_but(pbut[12],xx+xw*3+marx,yy+yw*2+mary,0);

  while(1)                             //無限迴圈
  {
    show_seg(pseg,xx+130,yy+20,vbuf,0);
    if(iflag) //0x01                  //若第一個位元為1,則表有效資料進入
    {
      touch_cnt=0;                            //begin to count
      push_cnt++;
      x=itx;y=ity;
      if(iflag==1)          //touch
      {
	key=1;
      }
      else
      {
	nosound();
	key=0;
      }
      iflag=0;
      {
	for(i=0;i<13;i++)
	{
	  if((x>pbut[i].locx) && (x<pbut[i].locx+pbut[i].hlen) &&   //meter adj
	    (y>pbut[i].locy) && (y<pbut[i].locy+pbut[1].vlen))
	  {
	    if(key==1)
	      sound(1500);   //disable; beep to warning
	    else
	    {
	      if(i==0)
		vbuf+=10000;
	      if(i==1)
		vbuf+=1000;
	      if(i==2)
		vbuf+=100;
	      if(i==3)
		vbuf+=10;
	      if(i==4)
		vbuf+=1;

	      if(i==5)
		vbuf-=10000;
	      if(i==6)
		vbuf-=1000;
	      if(i==7)
		vbuf-=100;
	      if(i==8)
		vbuf-=10;
	      if(i==9)
		vbuf-=1;

	      if(vbuf<0)
		vbuf=0;
	      if(vbuf>30000)
		vbuf=30000;

	      if(i==11)
	      {
		return val;
	      }

	      if(i==12)
	      {
		return vbuf;
	      }
	    }
	  }
	}
      }
    }
  }
}

void a109()
{
  int x,y,j,tmod,i,k,pchg,page=0,m,l=0;
  int color,yy;
  union KB key;
  char str[10];
  BUTTON pbut[3];
  SEGMENT sseg[48];
  SEGMENT vseg[48];
  yy=50;

  for(i=0;i<48;i++)
  {
    sseg[i].fcolor=0;              //black
    sseg[i].bcolor=0x0b;           //cyan
    sseg[i].efcolor=0;
    sseg[i].ebcolor=0x27;          //red
    sseg[i].scal=1.5;                //2 time scale
    sseg[i].point=2;               //2 point no.
    sseg[i].byte=4;                //4 digi no.
    sseg[i].solid=1;               //solid segment
    sseg[i].fmcolor=0x0;           //out frame(black)
    sseg[i].first=0;               //whether first draw(0:yes)
    sseg[i].errbuf=0;              //?
    sseg[i].type=2;
  }
  for(i=32;i<48;i++)
  {
    sseg[i].byte=5;                //4 digi no.
    sseg[i].point=0;                //4 digi no.
    sseg[i].type=0;                //4 digi no.
  }

  for(i=0;i<48;i++)
  {
    vseg[i].fcolor=0;              //black
    vseg[i].bcolor=0x0a;           //cyan
    vseg[i].efcolor=0;
    vseg[i].ebcolor=0x27;          //red
    vseg[i].scal=1.5;              //2 time scale
    vseg[i].point=2;               //point 2
    vseg[i].byte=4;                //4 digi no.
    vseg[i].solid=1;               //solid segment
    vseg[i].fmcolor=0x0;           //out frame(black)
    vseg[i].first=0;               //whether first draw(0:yes)
    vseg[i].errbuf=0;              //?
    vseg[i].type=2;
  }
  for(i=32;i<48;i++)
  {
    vseg[i].byte=5;                //5 digi no.
    vseg[i].point=0;               //point 0
    vseg[i].type=0;                //postive
  }

  for(i=0;i<3;i++)
  {
    pbut[i].lcolor=0x10;           //black
    pbut[i].color0=0x5c;           //light yellow
    pbut[i].color1=0x0e;           //yellow
    pbut[i].color2=0x74;           //deep yellow
    pbut[i].hlen=80;
    pbut[i].vlen=45;
    pbut[i].offsetx=10;            //border x
    pbut[i].offsety=10;            //border y
    pbut[i].statue=-1;             //init status=-1
    pbut[i].str_cnt=1;             //no string(no show)
    pbut[i].tcolor=0;              //color of text
  }
if(ch_eng==1)
 {
  strcpy(pbut[0].str0,"下頁");
  strcpy(pbut[1].str0,"離開");
  strcpy(pbut[2].str0,"儲存");
  pbut[0].str_cnt=pbut[1].str_cnt=pbut[2].str_cnt=4;
 }
else
 {
  strcpy(pbut[0].str0,"NEXT");
  strcpy(pbut[1].str0,"EXIT");
  strcpy(pbut[2].str0,"SAVE");
  pbut[0].str_cnt=pbut[1].str_cnt=pbut[2].str_cnt=1;
 }

a109_loop:
  rxin[page+5]=0;
  delay(10);
  outportb(0x3f8,0x3c);
  delay(10);
  outportb(0x3f8,page+5);
  pchg=1;

a109_loop1:

  k=page*16;
  for(i=0;i<48;i++)
  {
    sseg[i].first=0;               //whether first draw(0:yes)
    vseg[i].first=0;               //whether first draw(0:yes)
  }
  pbut[0].statue=-1;             //init status=-1
  pbut[1].statue=-1;             //init status=-1
  pbut[2].statue=-1;             //init status=-1

  setfillstyle(SOLID_FILL,0x0);
  gbar(1,1,1023,767);
  setlinestyle(0,0,3);
  setcolor(15);
  rectangle(1,1,1022,766);
  outportb(0x3f8,0x9e);
  set_data=0;

  if (page==2)
    m=5;   //第三頁只畫5個
  else
    m=16;
if(ch_eng==1)
  {
   chstr24(88,20,"設定值",0x0e);
   chstr24(197,20,"實際值",0x0e);
   chstr24(335,20,"預設值",0x0e);
   chstr24(610,20,"說      明",0x0e);
  }
else
  {
   chstr24(105,20,"SET",0x0e);
   chstr24(205,20,"REAL",0x0e);
   chstr24(320,20,"DEFAULT",0x0e);
   chstr24(630,20,"DESCRIPTION",0x0e);
  }

  for(i=0;i<m;i++)
  {
    itoa(i+1,str,10);
    chstr24(30,yy+5+i*40,str,0x0e);
    chstr24(310,yy+5+i*40,a109_si[a109_tbl[i+k]],0x0f);
    chstr24(470,yy+5+i*40,a109_n[a109_tbl[i+k]],0x0b);
  }
    settextstyle(0,0,5);
    itoa(page+1,str,10);
    puttextxy(480,700,str,0x0e,2);

  while(1)
  {
    if(rxin[page+5]==1 && pchg==1)
    {
      pchg=0;
      delay(10);
      outportb(0x3f8,0x3c);
      delay(10);
      outportb(0x3f8,page+2);
    }

    rx232();

    if(page==0 && rxin[2]==1 )
    {
      rxin[2]=0;
      rxinf[2]++;
      if(rxinf[2]%2)
	setcolor(15);
      else
	setcolor(0);
     settextstyle(0,0,1);
     outtextxy(545,730,"RX");
    }

    if(page==1 && rxin[3]==1 )
    {
      rxin[3]=0;
      rxinf[3]++;
      if(rxinf[3]%2)
	setcolor(15);
      else
	setcolor(0);
     settextstyle(0,0,1);
     outtextxy(545,730,"RX");    //?
    }

    if(page==2 && rxin[4]==1 )
    {
      rxin[4]=0;
      rxinf[4]++;
      if(rxinf[4]%2)
	setcolor(15);
      else
	setcolor(0);
     settextstyle(0,0,1);
     outtextxy(545,730,"RX");
    }

    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }

    if(iflag)
    {
      if(true)
      {
	if(true)
	{
	  touch_cnt=0;                            //begin to count
	  push_cnt++;
	  x=itx;
	  y=ity;
	  if(iflag==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
	  iflag=0;

	  for(i=0;i<m;i++)
	  {
	    if((x>sseg[a109_tbl[i+k]].locx) && (x<sseg[a109_tbl[i+k]].locx+sseg[a109_tbl[i+k]].wx) &&
	       (y>sseg[a109_tbl[i+k]].locy) && (y<sseg[a109_tbl[i+k]].locy+sseg[a109_tbl[i+k]].wy) )
	    {
	      if(tmod)
		sound(1500);
	      else
	      {
		if(passed)
		{
		  show_seg(sseg[a109_tbl[i+k]],80,yy+i*40,a109_s[a109_tbl[i+k]],1);
		  if(page==2)
		    a109_s[a109_tbl[i+k]] =inputbar5(450,180,a109_s[a109_tbl[i+k]],0);
		  else
		    a109_s[a109_tbl[i+k]] =inputbar(450,180,a109_s[a109_tbl[i+k]],2);

		  l=a109_s[a109_tbl[i+k]];

		  if(page!=2)
		  {
		    l=l*2048l/1000+2048;
		    if(l>2048)
		      l=l+1;
		    else
		      l=l-1;
		  }
		  delay(10);
		  outportb(0x3f8,0x1a);      //power on
		  delay(10);
		  if(page==2)
		    outportb(0x3f8,a109_tbl[i+k]-32+40);      //power on
		  else
		    outportb(0x3f8,a109_tbl[i+k]);       //power on
		  delay(10);
		  outportb(0x3f8,l%256);      //power on
		  delay(10);
		  outportb(0x3f8,l/256);      //power on
		  rxin[page+5]=0;
		  pchg=1;
		  goto a109_loop1;
		}
		else
		{
		   if(password(400,150,"INPUT PASSWORD",0)==1234)
		     passed=1;
		   goto a109_loop;
		}
	      }
	    }
	  }

	  for(i=0;i<2;i++)
	  {
	    if((x>pbut[i].locx) && (x<pbut[i].locx+pbut[i].hlen) &&
	      (y>pbut[i].locy) && (y<pbut[i].locy+pbut[i].vlen))
	    {
	      if(tmod)
		sound(1500);
	      if(tmod==0)
	      {
		if(i==0)
		{
		  page++;
		  if (page>=3) page=0;
		  goto a109_loop;
		}
		if(i==1)
		  return;
		if(i==2)
		{
		  return;
		}
	      }
	    }
	  }
	}
      }
    }

    for(i=0;i<m;i++)
    {

      if((a109_v[a109_tbl[i+k]] >= a109_s[a109_tbl[i+k]])^dirop[a109_tbl[i+k]])
	color=0;
      else
	color=1;

      show_seg(sseg[a109_tbl[i+k]],80,yy+i*40,a109_s[a109_tbl[i+k]],0);
      show_seg(vseg[a109_tbl[i+k]],190,yy+i*40,a109_v[a109_tbl[i+k]],color);
    }
    show_but(pbut[0],640,700,0);
    show_but(pbut[1],740,700,0);
//    show_but(pbut[2],840,700,0);

    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  return;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case F1:
	  page++;
	  if (page>=3) page=0;
	  goto a109_loop;
      }
    }
  }
}

void strprg()
{
  if(ch_eng==1)
  {
    strcpy(ledstr[0],"啟動");strcpy(ledstr[1],"");
    strcpy(ledstr[2],"預備");strcpy(ledstr[3],"");
    strcpy(ledstr[4],"啟動");strcpy(ledstr[5],"");
    strcpy(ledstr[6],"致能");strcpy(ledstr[7],"");
    strcpy(ledstr[8],"啟動");strcpy(ledstr[9],"");
    strcpy(ledstr[10],"故障");strcpy(ledstr[11],"");
    strcpy(ledstr[12],"短撬開關");strcpy(ledstr[13],"觸發");
    strcpy(ledstr[14],"離子電流");strcpy(ledstr[15],"過高");
    strcpy(ledstr[16],"輻射啟動");strcpy(ledstr[17],"");
    strcpy(ledstr[18],"微波測試");strcpy(ledstr[19],"負載");
    strcpy(ledstr[20],"門鎖");strcpy(ledstr[21],"");
    strcpy(ledstr[22],"外門鎖");strcpy(ledstr[23],"");
    strcpy(ledstr[24],"次系統");strcpy(ledstr[25],"正常");
    strcpy(ledstr[26],"冷卻系統");strcpy(ledstr[27],"正常");
    strcpy(ledstr[28],"行波管");strcpy(ledstr[29],"電弧");

    strcpy(ledstr[30],"平均");strcpy(ledstr[31],"體電流");
    strcpy(ledstr[32],"脈波");strcpy(ledstr[33],"過寬");
    strcpy(ledstr[34],"偏壓");strcpy(ledstr[35],"過低");
    strcpy(ledstr[36],"高壓");strcpy(ledstr[37],"過高");
    strcpy(ledstr[38],"高壓電流");strcpy(ledstr[39],"過大");
    strcpy(ledstr[40],"高壓");strcpy(ledstr[41],"過低");
    strcpy(ledstr[42],"峰值");strcpy(ledstr[43],"體電流");

    strcpy(ledstr[44],"導波管");strcpy(ledstr[45],"電弧");
    strcpy(ledstr[46],"工作比");strcpy(ledstr[47],"過大");
    strcpy(ledstr[48],"駐波比");strcpy(ledstr[49],"過高");
    strcpy(ledstr[50],"真空離子");strcpy(ledstr[51],"電流");
    strcpy(ledstr[52],"燈絲電壓");strcpy(ledstr[53],"過低");

    strcpy(meter_adj[0],"    陰極電壓    ");
    strcpy(meter_adj[1],"    集極電壓    ");
    strcpy(meter_adj[2],"  峰值陰極電流  ");
    strcpy(meter_adj[3],"   峰值體電流   ");
    strcpy(meter_adj[4],"   調節器電壓   ");
    strcpy(meter_adj[5],"  轉換電源電壓  ");
    strcpy(meter_adj[6],"    螺管電壓    ");
    strcpy(meter_adj[7],"  真空離子電壓  ");
    strcpy(meter_adj[8],"  轉換電源電流  ");
    strcpy(meter_adj[9],"    螺管電流    ");
    strcpy(meter_adj[10],"  真空離子電流  ");
    strcpy(meter_adj[11],"  +5V直流電源A  ");
    strcpy(meter_adj[12]," +15V直流電源A  ");
    strcpy(meter_adj[13]," -15V直流電源A  ");
    strcpy(meter_adj[14]," +25V直流電源A  ");
    strcpy(meter_adj[15],"  +5V直流電源B  ");
    strcpy(meter_adj[16]," +15V直流電源B  ");
    strcpy(meter_adj[17]," -15V直流電源B  ");
    strcpy(meter_adj[18]," +25V直流電源B  ");
    strcpy(meter_adj[19]," 真空離子電壓   ");
    strcpy(meter_adj[20]," 真空離子電流   ");

    for(int i=0;i<24;i++)
      output[i].str_cnt=4;
    strcpy(outputstr[0],"次系統"); strcpy(outputstr[1],"低壓致能");
    strcpy(outputstr[2],"門鎖"); strcpy(outputstr[3],"外門鎖");
    strcpy(outputstr[4],"離子電流"); strcpy(outputstr[5],"冷卻系統");
    strcpy(outputstr[6],"負載"); strcpy(outputstr[7],"天線");
    strcpy(outputstr[8],"燈絲半載"); strcpy(outputstr[9],"輻射啟動");
    strcpy(outputstr[10],"正常模式"); strcpy(outputstr[11],"待命模式");
    strcpy(outputstr[12],"偵錯邏輯致能"); strcpy(outputstr[13],"無重置");
    strcpy(outputstr[14],"短撬開關觸發"); strcpy(outputstr[15],"故障");
    strcpy(outputstr[16],"本機模式"); strcpy(outputstr[17],"戰備短路");
    strcpy(outputstr[18],"脈波啟動"); strcpy(outputstr[19],"脈波致能");
    strcpy(outputstr[20],"高壓預備"); strcpy(outputstr[21],"高壓啟動");
    strcpy(outputstr[22],"電源致能"); strcpy(outputstr[23],"電源啟動");

    if(txmode==0)
    {
      strcpy(inputstr[0],"外門鎖備用1");strcpy(inputstr[1],"外門鎖備用2");
      strcpy(inputstr[2],"BSC 致能");strcpy(inputstr[3],"短撬開關預備");
      strcpy(inputstr[4],"低壓短路開關");strcpy(inputstr[5],"螺管電壓");
      strcpy(inputstr[6],"無故障");strcpy(inputstr[7],"負載");
      strcpy(inputstr[8],"天線");strcpy(inputstr[9],"離子電源");
      strcpy(inputstr[10],"燈絲電壓");strcpy(inputstr[11],"偏壓");
      strcpy(inputstr[12],"+25V 電源B");strcpy(inputstr[13],"+15V 電源B");
      strcpy(inputstr[14],"輻射啟動");strcpy(inputstr[15],"後級放大左門鎖");
      strcpy(inputstr[16],"後級放大右門鎖");strcpy(inputstr[17],"高壓短路開關");
      strcpy(inputstr[18],"柵極電壓");strcpy(inputstr[19],"+5V 電源B");
      strcpy(inputstr[20],"高壓控制器");strcpy(inputstr[21],"高壓控制器氣流");
      strcpy(inputstr[22],"高壓櫃左門鎖");strcpy(inputstr[23],"高壓櫃右門鎖");
      strcpy(inputstr[24],"+25V 電源A");strcpy(inputstr[25],"+15V 電源A");
      strcpy(inputstr[26],"-15V 電源B");strcpy(inputstr[27],"高壓櫃上方氣流");
      strcpy(inputstr[28],"高壓櫃下方氣流");strcpy(inputstr[29],"行波管氣流");
      strcpy(inputstr[30],"脈波抑制");strcpy(inputstr[31],"+5V 電源A");
      strcpy(inputstr[32],"-15V 電源A");strcpy(inputstr[33],"矽控整流器水流");
      strcpy(inputstr[34],"微波負載水流");strcpy(inputstr[35],"後級放大濕度");
      strcpy(inputstr[36],"遙控重置");strcpy(inputstr[37],"微波負載");
      strcpy(inputstr[38],"高壓抑制");strcpy(inputstr[39],"行波管水流");
      strcpy(inputstr[40],"微波隔離器水流");strcpy(inputstr[41],"降壓開關水流");
      strcpy(inputstr[42],"正常模式");strcpy(inputstr[43],"戰備短路");
      strcpy(inputstr[44],"本機重置");strcpy(inputstr[45],"高壓箱櫃氣溫");
      strcpy(inputstr[46],"變壓器水流");strcpy(inputstr[47],"扼流器水流");
      strcpy(inputstr[48],"遙控");strcpy(inputstr[49],"燈絲半載");
      strcpy(inputstr[50],"待命模式");strcpy(inputstr[51],"水流溫度");
      strcpy(inputstr[52],"高壓箱櫃濕度");strcpy(inputstr[53],"後級放大氣溫");
      strcpy(inputstr[54],"高壓關閉");strcpy(inputstr[55],"脈波開啟");
      strcpy(inputstr[56],"脈波關閉");strcpy(inputstr[57],"高壓過低");
      strcpy(inputstr[58],"高壓過高");strcpy(inputstr[59],"導波管壓力");
      strcpy(inputstr[60],"電源開啟");strcpy(inputstr[61],"電源關閉");
      strcpy(inputstr[62],"高壓開啟");strcpy(inputstr[63],"短撬開關觸發");
      strcpy(inputstr[64],"離子電流備用");strcpy(inputstr[65],"離子電流");

      strcpy(testm_str[0],"+5V 電源B");strcpy(testm_str[1],"-15V 電源B");
      strcpy(testm_str[2],"+25V 電源B");strcpy(testm_str[3],"+15V 電源B");
      strcpy(testm_str[4],"+5V 電源A");strcpy(testm_str[5],"-15V 電源A");
      strcpy(testm_str[6],"+25V 電源A");strcpy(testm_str[7],"+15V 電源A");
      strcpy(testm_str[8],"變壓器水流");strcpy(testm_str[9],"扼流器水流");
      strcpy(testm_str[10],"行波管水流");strcpy(testm_str[11],"微波隔離器水流");
      strcpy(testm_str[12],"降壓開關水流");strcpy(testm_str[13],"矽控整流器水流");
      strcpy(testm_str[14],"微波負載水流");strcpy(testm_str[15],"高壓上方氣流");
      strcpy(testm_str[16],"高壓下方氣流");strcpy(testm_str[17],"行波管氣流");
      strcpy(testm_str[18],"高壓控制器氣流");strcpy(testm_str[19],"高壓左門鎖");
      strcpy(testm_str[20],"高壓右門鎖");strcpy(testm_str[21],"後級放大左門鎖");
      strcpy(testm_str[22],"後級放大右門鎖");strcpy(testm_str[23],"水流溫度");
      strcpy(testm_str[24],"高壓濕度");strcpy(testm_str[25],"後級放大氣溫");
      strcpy(testm_str[26],"高壓氣溫");strcpy(testm_str[27],"後級放大濕度");
      strcpy(testm_str[28],"離子電源");strcpy(testm_str[29],"燈絲電壓");
      strcpy(testm_str[30],"偏壓");strcpy(testm_str[31],"螺管電壓");
      strcpy(testm_str[32],"離子電流");strcpy(testm_str[33],"高壓控制器");
      strcpy(testm_str[34],"短撬開關預備");strcpy(testm_str[35],"導波管壓力");
      strcpy(testm_str[36],"高壓短路開關");strcpy(testm_str[37],"低壓短路開關");
      strcpy(testm_str[38],"測試負載");
    }
  }
  else
  {
    strcpy(ledstr[0],"ON");strcpy(ledstr[1],"");
    strcpy(ledstr[2],"READY");strcpy(ledstr[3],"");
    strcpy(ledstr[4],"ON");strcpy(ledstr[5],"");
    strcpy(ledstr[6],"ENABLE");strcpy(ledstr[7],"");
    strcpy(ledstr[8],"ON");strcpy(ledstr[9],"");
    strcpy(ledstr[10],"FAULT");strcpy(ledstr[11],"");
    strcpy(ledstr[12],"CROWBAR");strcpy(ledstr[13],"FIRED");
    strcpy(ledstr[14],"HI-ION");strcpy(ledstr[15],"CURRENT");
    strcpy(ledstr[16],"RADIATION");strcpy(ledstr[17],"ON");
    strcpy(ledstr[18],"RF TEST");strcpy(ledstr[19],"LOAD");
    strcpy(ledstr[20],"DOOR");strcpy(ledstr[21],"INTLK");
    strcpy(ledstr[22],"EX");strcpy(ledstr[23],"INTLK");
    strcpy(ledstr[24],"SUB SYS");strcpy(ledstr[25],"NORMAL");
    strcpy(ledstr[26],"COOLING");strcpy(ledstr[27],"NORMAL");
    strcpy(ledstr[28],"TWT");strcpy(ledstr[29],"ARC");
    strcpy(ledstr[30],"AVG BODY");strcpy(ledstr[31],"CURRENT");
    strcpy(ledstr[32],"PULSE");strcpy(ledstr[33],"WIDTH");
    strcpy(ledstr[34],"");strcpy(ledstr[35],"BIAS");
    strcpy(ledstr[36],"HV");strcpy(ledstr[37],"HIGH");
    strcpy(ledstr[38],"HVPS");strcpy(ledstr[39],"OVER CURRENT");
    strcpy(ledstr[40],"HV");strcpy(ledstr[41],"LOW");
    strcpy(ledstr[42],"PK BODY");strcpy(ledstr[43],"CURRENT");
    strcpy(ledstr[44],"WINDOW");strcpy(ledstr[45],"ARC");
    strcpy(ledstr[46],"DUTY");strcpy(ledstr[47],"CYCLE");
    strcpy(ledstr[48],"HIGH");strcpy(ledstr[49],"VSWR");
    strcpy(ledstr[50],"VAC-ION");strcpy(ledstr[51],"CURRENT");
    strcpy(ledstr[52],"");strcpy(ledstr[53],"FILAMENT");

    strcpy(meter_adj[0],"  BEAM VOLTAGE  ");
    strcpy(meter_adj[1],"  COLL VOLTAGE  ");
    strcpy(meter_adj[2],"   PEAK BEAM I  ");
    strcpy(meter_adj[3],"  PEAK BODY I   ");
    strcpy(meter_adj[4],"  REG. VOLTAGE  ");
    strcpy(meter_adj[5]," HVPS INVERTER V");
    strcpy(meter_adj[6],"   SOLENOID V   ");
    strcpy(meter_adj[7],"   VAC-ION V    ");
    strcpy(meter_adj[8]," HVPS INVERTER I");
    strcpy(meter_adj[9],"    SOLENOID I  ");
    strcpy(meter_adj[10],"    VAC-ION I   ");
    strcpy(meter_adj[11],"    +5V PSA    ");
    strcpy(meter_adj[12],"    +15V PSA   ");
    strcpy(meter_adj[13],"    -15V PSA   ");
    strcpy(meter_adj[14],"    +25V PSA   ");
    strcpy(meter_adj[15],"    +5V PSB    ");
    strcpy(meter_adj[16],"    +15V PSB   ");
    strcpy(meter_adj[17],"    -15V PSB   ");
    strcpy(meter_adj[18],"    +25V PSB   ");
    strcpy(meter_adj[19],"   VAC-ION V2  ");
    strcpy(meter_adj[20],"   VAC-ION I2  ");

    strcpy(outputstr[0],"SUB SYS");strcpy(outputstr[1],"LVPS EN");
    strcpy(outputstr[2],"DR INT");strcpy(outputstr[3],"EXT INT");
    strcpy(outputstr[4],"ION I");strcpy(outputstr[5],"COOLING");
    strcpy(outputstr[6],"LOAD");strcpy(outputstr[7],"ANT");
    strcpy(outputstr[8],"KA MODE");strcpy(outputstr[9],"RAD ON");
    strcpy(outputstr[10],"NORMAL");strcpy(outputstr[11],"STANDBY");
    strcpy(outputstr[12],"F/L EN");strcpy(outputstr[13],"NOT RST");
    strcpy(outputstr[14],"CB FIRD");strcpy(outputstr[15],"FAULT");
    strcpy(outputstr[16],"LOCAL");strcpy(outputstr[17],"BAT SHRT");
    strcpy(outputstr[18],"PLS ON");strcpy(outputstr[19],"PLS EN");
    strcpy(outputstr[20],"HV RDY");strcpy(outputstr[21],"HV ON");
    strcpy(outputstr[22],"PWR EN");strcpy(outputstr[23],"PWR ON");

    if(txmode==0)
    {
      strcpy(inputstr[0],"EXT INT1");strcpy(inputstr[1],"EXT INT2");
      strcpy(inputstr[2],"BSC EN");strcpy(inputstr[3],"CB RDY");
      strcpy(inputstr[4],"LV SW");strcpy(inputstr[5],"SOL");
      strcpy(inputstr[6],"NOT FLT");strcpy(inputstr[7],"LOAD");
      strcpy(inputstr[8],"ANT");strcpy(inputstr[9],"ION PS");
      strcpy(inputstr[10],"FIL");strcpy(inputstr[11],"BIAS");
      strcpy(inputstr[12],"+25V PSB");strcpy(inputstr[13],"+15V PSB");
      strcpy(inputstr[14],"RAD ON");strcpy(inputstr[15],"PA DIL");
      strcpy(inputstr[16],"PA DIR");strcpy(inputstr[17],"HV SW");
      strcpy(inputstr[18],"GRID");strcpy(inputstr[19],"+5V PSB");
      strcpy(inputstr[20],"HVC");strcpy(inputstr[21],"HVC AF");
      strcpy(inputstr[22],"HV DIL");strcpy(inputstr[23],"HV DIR");
      strcpy(inputstr[24],"+25V PSA");strcpy(inputstr[25],"+15V PSA");
      strcpy(inputstr[26],"-15V PSB");strcpy(inputstr[27],"HVUP AF");
      strcpy(inputstr[28],"HVDN AF");strcpy(inputstr[29],"TWT AF");
      strcpy(inputstr[30],"PLS INH");strcpy(inputstr[31],"+5V PSA");
      strcpy(inputstr[32],"-15V PSA");strcpy(inputstr[33],"SCR WF");
      strcpy(inputstr[34],"MW WF");strcpy(inputstr[35],"PA HUM");
      strcpy(inputstr[36],"REM RST");strcpy(inputstr[37],"RF LOAD");
      strcpy(inputstr[38],"HV INH");strcpy(inputstr[39],"TWT WF");
      strcpy(inputstr[40],"ISO WF");strcpy(inputstr[41],"BUCK WF");
      strcpy(inputstr[42],"NORMAL");strcpy(inputstr[43],"BAT SHRT");
      strcpy(inputstr[44],"LOC RST");strcpy(inputstr[45],"HV AT");
      strcpy(inputstr[46],"XFMR WF");strcpy(inputstr[47],"CHK WF");
      strcpy(inputstr[48],"REMOTE");strcpy(inputstr[49],"KA MODE");
      strcpy(inputstr[50],"STANDBY");strcpy(inputstr[51],"WT");
      strcpy(inputstr[52],"HV HUM");strcpy(inputstr[53],"PA AT");
      strcpy(inputstr[54],"HV OFF");strcpy(inputstr[55],"PLS ON");
      strcpy(inputstr[56],"PLS OFF");strcpy(inputstr[57],"HV LOW");
      strcpy(inputstr[58],"HV HI");strcpy(inputstr[59],"WG PRES");
      strcpy(inputstr[60],"PWR ON");strcpy(inputstr[61],"PWR OFF");
      strcpy(inputstr[62],"HV ON");strcpy(inputstr[63],"CB FIRD");
      strcpy(inputstr[64],"ION I SP");strcpy(inputstr[65],"ION I");

      strcpy(testm_str[0],"+5V PSB");strcpy(testm_str[1],"-15V PSB");   //happy
      strcpy(testm_str[2],"+25V PSB");strcpy(testm_str[3],"+15V PSB");
      strcpy(testm_str[4],"+5V PSA");strcpy(testm_str[5],"-15V PSA");
      strcpy(testm_str[6],"+25V PSA");strcpy(testm_str[7],"+15V PSA");
      strcpy(testm_str[8],"XFMR WF");strcpy(testm_str[9],"CHK WF");
      strcpy(testm_str[10],"TWT WF");strcpy(testm_str[11],"ISO WF");
      strcpy(testm_str[12],"BUCK WF");strcpy(testm_str[13],"SCR WF");
      strcpy(testm_str[14],"MW WF");strcpy(testm_str[15],"HVUP AF");
      strcpy(testm_str[16],"HVDN AF");strcpy(testm_str[17],"TWT AF");
      strcpy(testm_str[18],"HVC AF");strcpy(testm_str[19],"HV DIL");
      strcpy(testm_str[20],"HV DIR");strcpy(testm_str[21],"PA DIL");
      strcpy(testm_str[22],"PA DIR");strcpy(testm_str[23],"WT");
      strcpy(testm_str[24],"HV HUM");strcpy(testm_str[25],"PA AT");
      strcpy(testm_str[26],"HV AT");strcpy(testm_str[27],"PA HUM");
      strcpy(testm_str[28],"ION PS");strcpy(testm_str[29],"FIL");
      strcpy(testm_str[30],"BIAS");strcpy(testm_str[31],"SOL PS");
      strcpy(testm_str[32],"ION I");strcpy(testm_str[33],"HVC");
      strcpy(testm_str[34],"CB RDY");strcpy(testm_str[35],"WG PRES");
      strcpy(testm_str[36],"HV SW");strcpy(testm_str[37],"LV SW");
      strcpy(testm_str[38],"LOAD");
    }
  }
}

void chksave()
{
  static unsigned char c[4];
  unsigned char buf0,buf1,buf2,buf3;
  SDATA sdata;
  static begin=0;
  buf0=0;

  buf0=(buf0<<1) + outputv[10];    //normal
  buf0=(buf0<<1) + outputv[11];    //standby
  buf0=(buf0<<1) + outputv[8];     //ka mode
  buf0=(buf0<<1) + outputv[14];    //cb fired
  buf0=(buf0<<1) + outputv[9];     //rad on
  buf0=(buf0<<1) + outputv[17];    //bat shrt
  buf0=(buf0<<1) + outputv[6];     //load
  buf0=(buf0<<1) + outputv[16];    //local

  buf1=0;
  buf1=(buf1<<1) + inputv[17];     //hv sw
  buf1=(buf1<<1) + inputv[3];      //cb rdy
  buf1=(buf1<<1) + inputv[20];     //hvc 
  buf1=(buf1<<1) + inputv[11];     //bias
  buf1=(buf1<<1) + inputv[5];      //sol
  buf1=(buf1<<1) + inputv[9];      //ion ps
  buf1=(buf1<<1) + outputv[4];     //ion i   ???
  buf1=(buf1<<1) + inputv[10];     //fil

  buf2=0;
  buf2=(buf2<<1) + inputv[36];     //rem rst
  buf2=(buf2<<1) + inputv[37];     //rf load
  buf2=(buf2<<1) + outputv[15];    //fault
  buf2=(buf2<<1) + (inputv[52]|inputv[35]);  //hum
  buf2=(buf2<<1) + (inputv[53]|inputv[45]);  //at
  buf2=(buf2<<1) + outputv[5];     //cooling
  buf2=(buf2<<1) + outputv[2];     //dr int
  buf2=(buf2<<1) + inputv[4];      //lv sw

  buf3=0;
  buf3=(buf3<<1) + inputv[42];     //normal
  buf3=(buf3<<1) + inputv[50];     //standby
  buf3=(buf3<<1) + inputv[49];     //ka mode

  buf0=buf0^255;
  buf1=buf1^0x13;
  buf2=buf2^0xe0;
  buf3=buf3^255;

  if( buf0!=c[0] || buf1!=c[1] || buf2!=c[2] || buf3!=c[3] || begin==0 )
  {
    c[0]=buf0;
    c[1]=buf1;
    c[2]=buf2;
    c[3]=buf3;
    sdata.c[0]=buf0;
    sdata.c[1]=buf1;
    sdata.c[2]=buf2;
    sdata.c[3]=buf3;
    getdate(&sdata.cur_d);
    gettime(&sdata.cur_t);
    if(begin==0)
      sdata.status=0xab;
    else
      sdata.status=0xcd;
    fseek(sdataf,seekp*13+2,0);
    fwrite(&sdata,sizeof(SDATA),1,sdataf);
    seekp++;
    if(seekp>=2000)
      seekp=0;
    fseek(sdataf,0l,0);
    fwrite(&seekp,sizeof(int),1,sdataf);
    begin=1;
    sdata_cnt=0;
    saved=1;
  }
  else
  {
    if(saved==1)
    {
      if(sdata_cnt>100)
      {
	fflush(sdataf);
	saved=0;
      }
    }
  }
}

void rdata()
{
  SDATA sdata;
  BUTTON rbut[4];
  int page=0;
  int rbutv[4],i,x,y,dx,dy,tmod,j,k;
  union KB key;
  unsigned char str[10];
  for(i=0;i<4;i++)
  {
    rbut[i].lcolor=0x10;           //black
    rbut[i].color0=0x5c;           //light yellow
    rbut[i].color1=0x0e;           //yellow
    rbut[i].color2=0x74;           //deep yellow
    rbut[i].hlen=90;
    rbut[i].vlen=45;
    rbut[i].offsetx=6;            //border x
    rbut[i].offsety=6;            //border y
    rbut[i].statue=-1;             //init status=-1
    rbut[i].str_cnt=0;             //no string(no show)
    rbut[i].tcolor=0;              //color of text
    rbut[i].type=0;
    rbutv[i]=0;
  }
if(ch_eng==1)
 {
  rbut[0].str_cnt=rbut[1].str_cnt=rbut[2].str_cnt=rbut[3].str_cnt=4;               //1 string
  strcpy(rbut[0].str0,"離開");
  strcpy(rbut[1].str0,"上頁");
  strcpy(rbut[2].str0,"下頁");
  strcpy(rbut[3].str0,"更新");
 }
else
 {
  rbut[0].str_cnt=1;               //1 string
  strcpy(rbut[0].str0,"ESC");
  rbut[1].str_cnt=1;               //1 string
  strcpy(rbut[1].str0,"PAGE UP");
  rbut[2].str_cnt=1;               //1 string
  strcpy(rbut[2].str0,"PAGE DN");
  rbut[3].str_cnt=1;               //1 string
  strcpy(rbut[3].str0,"RE NEW");
 }
  setfillstyle(SOLID_FILL,0);
  gbar(0,0,1023,767);              //draw background
  setfillstyle(SOLID_FILL,0);
  settextstyle(0,0,2);
  for(i=0;i<27;i++)
  {
    chstr16c(68+i*27,50,sdata_str[26-i],15);
  }

page_chg:
  i=seekp;
  i--;
  k=0;
  i=i-page*25;

  x=70;
  y=160;
  dx=27;
  dy=20;
  setfillstyle(SOLID_FILL,0);
  settextstyle(0,0,1);
  gbar(0,y,1023,700);        //draw background

  while(i>=0)
  {
    fseek(sdataf,i*13+2,0);
    fread(&sdata,sizeof(SDATA),1,sdataf);

    setcolor(15);
    itoa(k+1,str,10);
    outtextxy(40,y+k*dy,str);

    for(j=0;j<27;j++)
    {
      if( sdata.c[(26-j)/8] & bit_trans[(26-j)%8] )
      {
	setcolor(13);
	outtextxy(x+j*dx,y+k*dy,"1");
     }
      else
      {
	setcolor(14);
	outtextxy(x+j*dx,y+k*dy,"0");
      }
    }

    if(seekp==(i+1))
      setcolor(11);
    else
      setcolor(10);

    itoa(sdata.cur_d.da_year,str,10);
    outtextxy(x+j*dx,y+k*dy,str);

    itoa(sdata.cur_d.da_mon,str,10);
    outtextxy(x+j*dx+40,y+k*dy,str);

    itoa(sdata.cur_d.da_day,str,10);
    outtextxy(x+j*dx+60,y+k*dy,str);

    outtextxy(x+j*dx+80,y+k*dy,"--");

    itoa(sdata.cur_t.ti_hour,str,10);
    outtextxy(x+j*dx+100,y+k*dy,str);

    itoa(sdata.cur_t.ti_min,str,10);
    outtextxy(x+j*dx+120,y+k*dy,str);

    itoa(sdata.cur_t.ti_sec,str,10);
    outtextxy(x+j*dx+140,y+k*dy,str);
    setcolor(14);
    if(sdata.status=='\xab')
      outtextxy(x+j*dx+170,y+k*dy,"PowOn");
    k++;
    i--;
    if(k>=25)
      break;
  }
  setcolor(15);
  gbar(20,700,150,760);
  settextstyle(0,0,2);
  itoa(page+1,str,10);

  outtextxy(40,720,"PAGE");
  outtextxy(110,720,str);

  while(1)
  {
    rx232();
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    if(iflag)
    {
      if(true)
      {
	if(true)
	{
	  x=itx;
	  y=ity;
	  if(iflag==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
	  iflag=0;
	  for(i=0;i<4;i++)
	  {
	    if((x>rbut[i].locx) && (x<rbut[i].locx+rbut[i].hlen) &&
		 (y>rbut[i].locy) && (y<rbut[i].locy+rbut[i].vlen))
	    {
	      if(tmod)
		sound(1500);
		rbutv[i]=tmod;
	      if(tmod==0)
	      {
		if(i==0)
		  return;
		if(i==1)
		{
		  page++;
		  if((seekp-1-page*25)<0)
		    page--;
		  goto page_chg;

		}
		if(i==2)
		{
		  page--;
		  if(page<0)
		    page=0;
		  goto page_chg;
		}

		if(i==3)
		{
		  page=0;
		  goto page_chg;
		}
	      }
	    }
	  }
	}
      }
    }
    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  return;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case F1:
	  return;
	case F2:
	 outputv[15]=outputv[15] ^1;
	 rx232();
	 goto page_chg;
	case F6:
	 outputv[16]=outputv[16] ^1;
	 rx232();
	 goto page_chg;
      }
    }
    show_but(rbut[0],320,700,rbutv[0]);
    show_but(rbut[1],420,700,rbutv[1]);
    show_but(rbut[2],520,700,rbutv[2]);
    show_but(rbut[3],620,700,rbutv[3]);
  }
}
#include"headw.h"
#include"shinli.h"


//#define GOFF_F 0
//#define GOFF_B 14
//#define GON_F  0
//#define GON_B  1



//#define YOFF_F 0 //0
//#define YOFF_B 14 //6
//#define YON_F  0 //9
//#define YON_B  1  //14


//#define ROFF_F 0 //0
//#define ROFF_B 14//4
//#define RON_F  0 //1
//#define RON_B  1  //13

#define GOFF_F 7
#define GOFF_B 2
#define GON_F  0
#define GON_B  10


#define YOFF_F 7
#define YOFF_B 6
#define YON_F  0
#define YON_B  14


#define ROFF_F 7
#define ROFF_B 4
#define RON_F  0
#define RON_B  13

int emu_k=0;
int debug_f=0;
int keybo_start_f=1,keybo_strchg_f=1;
char keybo_str[40];
int  set_enable_f=0;
int disperr_cnt=0;

typedef struct
{
  int flag;
  int off_f,off_b,on_f,on_b;
  char onstr[15];
  char offstr[15];
}ICON;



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



char err_str1[][40]=
{
  " 1: +5V LVPS             ",
  " 2:                      ",
  " 3:                      ",
  " 4:                      ",
  " 5: LOW FIL BIAS VOLTAGE ",
  " 6:                      ",
  " 7:                      ",
  " 8: +25V LVPS            ",
  " 9: -15V LVPS            ",
  "10: +5V A                ",
  "11: +15V A               ",
  "12:                      ",
  "13: +24V A               ",
  "14: -15V A               ",
  "15: +15V LVPS            ",
  "16:                      ",

  " 1:                      ",
  " 2: PEAK CATHODE CURRENT ",
  " 3: WIDE PULSE WIDTH     ",
  " 4: AVE BODY CURRENT     ",
  " 5: LOW BIAS VOLTAGE     ",
  " 6: HVPS HIGH            ",
  " 7: HVPS OVER CURRENT    ",
  " 8:                      ",
  " 9:                      ",
  "10: PEAK BODY CURRENT    ",
  "11: WINDOW ARC           ",
  "12: EXCESS DUTY CYCLE    ",
  "13: HIGH REF POWER       ",
  "14: VAC-ION CURRENT      ",
  "15:                      ",
  "16: HVPS LOW             ",

  " 1: TIMER U22            ",
  " 2: TIMER U23            ",
  " 3: TIMER U25            ",
  " 4: TIMER U24            ",
  " 5: TIMER U27            ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
};

char err_str2[][40]=
{
  " 1: +5V LVPS             ",
  " 2: PEAK CATHODE CURRENT ",
  " 3: WIDE PULSE WIDTH     ",
  " 4: AVE BODY CURRENT     ",
  " 5: LOW BIAS VOLTAGE     ",
  " 6: HVPS HIGH            ",
  " 7: HVPS OVER CURRENT    ",
  " 8: +25V                 ",
  " 9: -15V LVPS            ",
  "10: PEAK BODY CURRENT    ",
  "11: WINDOW ARC           ",
  "12: EXCESS DUTY CYCLE    ",
  "13: HIGH REF POWER       ",
  "14: VAC-ION CURRENT      ",
  "15: +15V LVPS            ",
  "16: HVPS LOW             ",

  " 1: +5V LVPS             ",
  " 2: PEAK CATHODE CURRENT ",
  " 3: WIDE PULSE WIDTH     ",
  " 4: AVE BODY CURRENT     ",
  " 5: LOW BIAS VOLTAGE     ",
  " 6: HVPS HIGH            ",
  " 7: HVPS OVER CURRENT    ",
  " 8: RADIATION            ",
  " 9: -15V LVPS            ",
  "10: PEAK BODY CURRENT    ",
  "11: WINDOW ARC           ",
  "12: EXCESS DUTY CYCLE    ",
  "13: HIGH REF POWER       ",
  "14: VAC-ION CURRENT      ",
  "15: NOT COLD STANDBY     ",
  "16: HVPS LOW             ",

  " 1: TIMER U22            ",
  " 2: TIMER U23            ",
  " 3: TIMER U25            ",
  " 4: TIMER U24            ",
  " 5: TIMER U27            ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
  "                         ",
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
int keybo(char *value,char* title);
int set_mode(char *value,char* title);
char *input_bar(char *fstr,int xx,int yy);
void insv(char* ch,char* str);






/*
  ICON in_icon2[66]={
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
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
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PS  ","  +5V PS "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS ON  "," PLS ON  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR OFF "," PWR OFF "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BSC EN  "," BSC EN  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR2 RDY"," BVR2 RDY"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," GR PS1  "," GR PS1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," -15V PS "," -15V PS "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV INH  "," HV INH  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," LOC RST "," LOC RST "},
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
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV AT  ","  HV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   WT    ","   WT    "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV LOW  "," HV LOW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL PS1 "," SOL PS1 "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," BIAS 1  "," BIAS 1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT DI  "," TWT DI  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 AF "," TWT1 AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV SW  ","  HV SW  "},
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
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV2 WF  "," HV2 WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 WF "," TWT1 WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," INV AT  "," INV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," WG PRES "," WG PRES "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I2  "," ION I2  "},
  };








  ICON in_icon1[66]={
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT1"," EXT INT1"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," NOT FLT "," NOT FLT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PSB"," +25V PSB"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  GRID   ","  GRID   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PSA"," +25V PSA"},
  { 1,ROFF_F,ROFF_B,RON_F,RON_B," PLS INH "," PLS INH "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REM RST "," REM RET "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REMOTE  "," REMOTE  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," HV OFF  "," HV OFF  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR ON  "," PWR ON  "}, //

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT2"," EXT INT2"},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PSB"," +15V PSB"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PSB "," +5V PSB "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PSA"," +15V PSA"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PSA "," +5V PSA "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS ON  "," PLS ON  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR OFF "," PWR OFF "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BSC EN  "," BSC EN  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  ","  RAD ON "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HVC    ","   HVC   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," -15V PSB"," -15V PSB"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," -15V PSA"," -15V PSA"},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV INH  "," HV INH  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," LOC RST "," LOC RST "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS OFF "," PLS OFF "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  HV ON  ","  HV ON  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CB RDY  "," CB RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS  "," ION PS  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA DIL  "," PA DIL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVC AF  "," HVC AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVUP AF "," HVUP AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SCR WF  "," SCR WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT WF  "," TWT WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV AT  ","  HV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   WT    ","   WT    "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV LOW  "," HV LOW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  LV SW  ","  LV SW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"   FIL   ","   FIL   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA DIR  "," PA DIR  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV DIL  "," HV DIL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVDN AF "," HVDN AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  MW WF  ","  MW WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ISO WF  "," ISO WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," XFMR WF "," XFMR WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV HUM  "," HV HUM  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  HV HI  "," HV HI   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I SP"," ION I SP"},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   SOL   ","   SOL   "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  BIAS   ","  BIAS   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV SW  ","  HV SW  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV DIR  "," HV DIR  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT AF  "," TWT AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA HUM  "," PA HUM  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BUCK EF "," BUCK WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CHK WF  "," CHK WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  PA AT  ","  PA AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," WG PRES "," WG PRES "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  ION I  ","  ION I  "},
  };


  ICON out_icon2[24]={
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," SUB SYS "," SUB SYS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," DR INT  "," DR INT  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  ION I  ","  ION I  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," F/L EN  "," F/L EN  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOCAL  "," LOCAL   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS ON  "," PLS ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV RDY  "," HV RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR EN  "," PWR EN  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"F/B SL EN","F/B SL EN"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," COOLING "," COOLING "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," NOT RST "," NOT RST "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  FAULT  ","  FAULT  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS EN  "," PLS EN  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  HV ON  ","  HV ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR ON  "," PWR ON  "},
  };



  ICON out_icon1[24]={
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," SUB SYS "," SUB SYS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," DR INT  "," DR INT  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  ION I  ","  ION I  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," F/L EN  "," F/L EN  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOCAL  "," LOCAL   "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS ON  "," PLS ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV RDY  "," HV RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR EN  "," PWR EN  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," LVPS EN "," LVPS EN "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," COOLING "," COOLING "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," NOT RST "," NOT RST "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  FAULT  ","  FAULT  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS EN  "," PLS EN  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  HV ON  ","  HV ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR ON  "," PWR ON  "},
  };

*/


  ICON in_icon2[66]={
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BSC EN  "," BSC EN  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CB RDY  "," CB RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL PS1 "," SOL PS1 "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL PS2 "," SOL PS2 "},
  /////////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," NOT FLT "," NOT FLT "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS2 "," ION PS2 "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," BIAS 1  "," BIAS 1  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," BIAS 2  "," BIAS 2  "},
  //////////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," C/M DI  "," C/M DI  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS1 "," ION PS1 "},
  //////////////////////////////
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," GR PS2  "," GR PS2  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR1 RDY"," BVR1 RDY"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR2 RDY"," BVR2 RDY"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BVR AF  "," BVR AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT DI  "," TWT DI  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SIDE DI "," SIDE DI "},
  ///////////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PS "," +25V PS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PS "," +15V PS "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," GR PS1  "," GR PS1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CAB AF  "," CAB AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 AF "," TWT1 AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT2 AF "," TWT2 AF "},
  ///////////////////////////////
  { 1,ROFF_F,ROFF_B,RON_F,RON_B," PLS INH "," PLS INH "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PS  ","  +5V PS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," -15V PS "," -15V PS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SOL WF  "," SOL WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV SW  ","  HV SW  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  SPARE  ","  SPARE  "},
  ///////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REM RST "," REM RET "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV INH  "," HV INH  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT2 WF "," TWT2 WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  MW WF  ","  MW WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV2 WF  "," HV2 WF  "},
  ////////////////////////////////
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," LOC RST "," LOC RST "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV AT  ","  HV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV1 WF  "," HV1 WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT1 WF "," TWT1 WF "},
  //////////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REMOTE  "," REMOTE  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   WT    ","   WT    "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT AT  "," TWT AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," INV AT  "," INV AT  "},
  ////////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," HV OFF  "," HV OFF  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS ON  "," PLS ON  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS OFF "," PLS OFF "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV LOW  "," HV LOW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  HV HI  "," HV HI   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," WG PRES "," WG PRES "},
  //////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR ON  "," PWR ON  "}, //
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR OFF "," PWR OFF "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  HV ON  ","  HV ON  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I1  "," ION I1  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I2  "," ION I2  "},
  };























































































  ICON in_icon1[66]={
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT1"," EXT INT1"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT2"," EXT INT2"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BSC EN  "," BSC EN  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CB RDY  "," CB RDY  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  LV SW  ","  LV SW  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   SOL   ","   SOL   "},
  ///////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," NOT FLT "," NOT FLT "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION PS  "," ION PS  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"   FIL   ","   FIL   "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  BIAS   ","  BIAS   "},
  /////////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PSB"," +25V PSB"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PSB"," +15V PSB"},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  ","  RAD ON "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA DIL  "," PA DIL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA DIR  "," PA DIR  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV SW  ","  HV SW  "},
  /////////////////////////////
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  GRID   ","  GRID   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PSB "," +5V PSB "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HVC    ","   HVC   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVC AF  "," HVC AF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV DIL  "," HV DIL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV DIR  "," HV DIR  "},
  //////////////////////////////
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +25V PSA"," +25V PSA"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +15V PSA"," +15V PSA"},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," -15V PSB"," -15V PSB"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVUP AF "," HVUP AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HVDN AF "," HVDN AF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT AF  "," TWT AF  "},
  ///////////////////////////////
  { 1,ROFF_F,ROFF_B,RON_F,RON_B," PLS INH "," PLS INH "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," +5V PSA "," +5V PSA "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," -15V PSA"," -15V PSA"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," SCR WF  "," SCR WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  MW WF  ","  MW WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PA HUM  "," PA HUM  "},
  //////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REM RST "," REM RET "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RF LOAD "," RF LOAD "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV INH  "," HV INH  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," TWT WF  "," TWT WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ISO WF  "," ISO WF  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," BUCK WF "," BUCK WF "},
  //////////////////////////////
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," LOC RST "," LOC RST "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  HV AT  ","  HV AT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," XFMR WF "," XFMR WF "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," CHK WF  "," CHK WF  "},
  ///////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," REMOTE  "," REMOTE  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"   WT    ","   WT    "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV HUM  "," HV HUM  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  PA AT  ","  PA AT  "},
  ///////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," HV OFF  "," HV OFF  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS ON  "," PLS ON  "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PLS OFF "," PLS OFF "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," HV LOW  "," HV LOW  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  HV HI  "," HV HI   "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," WG PRES "," WG PRES "},
  //////////////////////////////
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR ON  "," PWR ON  "}, //
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," PWR OFF "," PWR OFF "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  HV ON  ","  HV ON  "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," ION I SP"," ION I SP"},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"  ION I  ","  ION I  "},
  };


























  ICON out_icon2[24]={
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," SUB SYS "," SUB SYS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B,"F/B SL EN","F/B SL EN"},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," DR INT  "," DR INT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},

  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  ION I  ","  ION I  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," COOLING "," COOLING "},

  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," F/L EN  "," F/L EN  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," NOT RST "," NOT RST "},

  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  FAULT  ","  FAULT  "},

  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOCAL  "," LOCAL   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS ON  "," PLS ON  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS EN  "," PLS EN  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV RDY  "," HV RDY  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  HV ON  ","  HV ON  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR EN  "," PWR EN  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR ON  "," PWR ON  "},
  };



  ICON out_icon1[24]={
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," SUB SYS "," SUB SYS "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," LVPS EN "," LVPS EN "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," DR INT  "," DR INT  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," EXT INT "," EXT INT "},

  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  ION I  ","  ION I  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," COOLING "," COOLING "},

  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOAD   ","  LOAD   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B,"  ANT    ","  ANT    "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," KA MODE "," KA MODE "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," RAD ON  "," RAD ON  "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," NORMAL  "," NORMAL  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," STANDBY "," STANDBY "},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," F/L EN  "," F/L EN  "},
  { 1,YOFF_F,YOFF_B,YON_F,YON_B," NOT RST "," NOT RST "},

  { 0,ROFF_F,ROFF_B,RON_F,RON_B," CB FIRD "," CB FIRD "},
  { 0,ROFF_F,ROFF_B,RON_F,RON_B,"  FAULT  ","  FAULT  "},

  { 1,YOFF_F,YOFF_B,YON_F,YON_B,"  LOCAL  "," LOCAL   "},
  { 0,YOFF_F,YOFF_B,YON_F,YON_B," BAT SHRT"," BAT SHRT"},

  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS ON  "," PLS ON  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B," PLS EN  "," PLS EN  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," HV RDY  "," HV RDY  "},
  { 0,GOFF_F,GOFF_B,GON_F,GON_B,"  HV ON  ","  HV ON  "},

  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR EN  "," PWR EN  "},
  { 1,GOFF_F,GOFF_B,GON_F,GON_B," PWR ON  "," PWR ON  "},
  };

















  ICON *in_icon;
  ICON *out_icon;






union TEMP
   {
     unsigned char a[2];
     unsigned int i;
   };


char bit_trans[8]={1,2,4,8,16,32,64,128};

unsigned char emutbl[]=
    {
      0x38,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
      0x00,0x01,0x02,0x00,0x01,0x02,0x00,0x01,0x02,0x00,
    } ;

int input_mode[]=
  {
    3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,
  };
int output_mode[]=
  {
    3,3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,3,
  };


char input_mode_tbl[72]={   60,61,62,54,55,56,48,43, //0
			44,42,50,49,36,37, 2,26, //8
			18,19,20,12,13, 7, 8, 0, //16
			 1,63,64,65,59,51,52,53, //24
			45,46,47,39,40,41,33,34, //32
			35,27,28,29,21,22,23,15, //40
			16,17, 9, 3, 4, 5,66,66, //48        // ;66
			38,30,57,58,10,11,25,32, //56
			31,24,14, 6,66,66,66,66   };  //66 沒用

char inputo_mode_tbl[68]={  23,24,14,51,52,53,67,21,
			22,50,60,61,19,20,66,47,
			48,49,16,17,18,44,45,46,
			65,62,15,41,42,43,57,64,
			63,38,39,40,12,13,56,35,
			36,37, 9, 7, 8,32,33,34,
			 6,11,10,29,30,31, 3, 4,             // ;66
			 5,58,59,28, 0, 1, 2,25,
			26,27,54,55,              };  //66 沒用

char output_mode_tbl[24]={  23,21,19,18, 5,22, 7, 1,16, 8,    //rs232 轉換對應表
			    13,14,17, 4, 2,20,11, 0,12, 9,
			    15, 6, 3,10                    };

char outputo_mode_tbl[24]={  17, 7,14,22,13, 4,21, 6, 9,19,    //rs232 轉換對應表
			     23,16,18,10,11,20, 8,12, 3, 2,
			     15, 1, 5, 0                    };



int tube2=0;
int rxmod=100,rxmod_buf=100,rxcnt,debug=0;
int errval[40];
int errdn[100];
int inchg,incolor;
//int errup[20];
//int timset[5];
unsigned char mod0_buf[100],mod1_buf[100],mod2_buf[100],mod3_buf[100];
unsigned int chksum;
int errset=0,setf=0;
TEMP temp;
MOUSE mus;

void main()
{
  union KB key;
  char *s,rs232_buf,temp,temp1;
  int x,y,a,rs232_back,i,j,k,l;
  char str[20];
  float buf;
  _background_attrib(0);
  _cursor(15,0);
  union REGS inreg;
  union REGS outreg;
  inreg.h.ah=0x0b;
  inreg.h.bh=1;
  inreg.h.bl=0;
  int86(0x10,&inreg,&outreg);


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
//////////////////////////////////////////
//  inreg.h.ah=0x10;
//  inreg.h.al=0x00;
//  inreg.h.bh=164;
//  inreg.h.bl=8;                //rf
//  int86(0x10,&inreg,&outreg);
////////////////////////////////////////////







  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke(' ',x,y,0,0,0,0);



  in_icon=in_icon1;
  out_icon=out_icon1;
  for(x=0;x<90;x++)
    disp_io();

//  input_bar("test",10,2);
//  bioscom(0,0x03|0x00|0x00|0xe0,1);
//  outportb(0x2fb,0x80);
//  outportb(0x2f8,0x30);
//  outportb(0x2f9,0x00);
//  outportb(0x2fb,0x03);
//  outportb(0x2fc,0x03);
//  outportb(0x2f9,0x00);
////////////////////////////////////////
  _cursor(-1,1);
  Mouse_reset();
  Mouse_yrang();
  Mouse_setxy(300,220);
  Mouse_on();








////////////////////////////////////////
  outportb(0x3fb,0x80);
  outportb(0x3f8,6);
  outportb(0x3f9,0);
  outportb(0X3fb,0x0b);  //8.n.1
  outportb(0X3fc,0x02);
  outportb(0X3f9,0x00);
  delay(500);
  outportb(0x3f8,0x38);
  delay(100);
  outportb(0x3f8,0x38);
  delay(100);
  outportb(0x3f8,0xb2);

  while(1)
  {
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    while(!bioskey(1))
    {
      if(tube2==1)
      {
	in_icon=in_icon2;
	out_icon=out_icon2;
      }
      else
      {
	in_icon=in_icon1;
	out_icon=out_icon1;
      }
      if(Get_Mouse(&mus))
      {
	if(mus.button==0x0004)
	if(320<=mus.x && mus.x<392 )
	if(  8<=mus.y && mus.y<16  )
	{
	  if(rxmod_buf==0)
	  {
	    outportb(0x3f8,0xa1);
//	    outportb(0x3f8,0x49);       //$$
	    errset=0;
	  }
	  if(rxmod_buf==1)
	  {
	    outportb(0x3f8,0x38);
	    errset=0;
	  }
	  debug++;
	}
//////////////////////////////////////////////////
	if(mus.button==0x0004)
	if(400<=mus.x && mus.x<472 )
	if(  8<=mus.y && mus.y<16  )
	{
	  if(rxmod_buf==0)
	  {
	    strcpy(keybo_str,"");
	    keybo(keybo_str,"INPUT PASSWORD");
	    set_enable_f=0;
	    if(!strcmp(keybo_str,"1234"))
	    {
	      set_enable_f=1;
	    }
	  }
	  if(rxmod_buf==1)
	  {
	    disperr_cnt++;
	    if(disperr_cnt>2)
	      disperr_cnt=0;
	    disp_errstr();
	    disp_errset(0);

	  }
	}
/////////////////////////////////////////////////////////
	if(mus.button==0x0004)
	if(320<=mus.x && mus.x<400 )
	if(160<=mus.y && mus.y<168 )
	{
	  if(rxmod_buf==1)
	  {
	    if(rxmod_buf==1)
	      out_data();
	    errset=0;
	  }
	}
/////////////////////////////////////////////////////////
	if(rxmod_buf==0)
	if(set_enable_f)
	{
	  k=0;
	  for(i=0;i<11;i++)
	  for(j=0;j<6;j++)
	  {
	    if(mus.button==0x0004)
	    {
	      if(0+j*80<=mus.x && mus.x<72+j*80 )
	      if( 24+i*16<=mus.y && mus.y<32+i*16  )
	      {
		strcpy(keybo_str,"");
		if(input_mode[k]==3)
		  strcpy(keybo_str,"NORMAL");
		if(input_mode[k]==2)
		  strcpy(keybo_str,"ON");
		if(input_mode[k]==1)
		  strcpy(keybo_str,"OFF");
		if(input_mode[k]==0)
		  strcpy(keybo_str,"XOR");
		l=set_mode(keybo_str,in_icon[k].onstr);
		if(l)
		{
		  l--;
		  outportb(0x3f8,0x9b);
		  delay(5);
		  outportb(0x3f8,inputvo_tbl[k]+24);
		  delay(5);
		  outportb(0x3f8,l);
		  delay(5);
		}
	      }
	    }
	    k++;
	  }
	}
////////////////////////////////////////////////////////////////
	if(rxmod_buf==0)
	if(set_enable_f)
	{
	  k=0;
	  for(i=0;i<12;i++)
	  for(j=0;j<2;j++)
	  {
	    if(mus.button==0x0004)
	    {
	      if(0+(j+6)*80<=mus.x && mus.x<72+(j+6)*80 )
	      if( 8+i*16<=mus.y && mus.y<16+i*16  )
	      {
		strcpy(keybo_str,"");
		if(output_mode[k]==3)
		  strcpy(keybo_str,"NORMAL");
		if(output_mode[k]==2)
		  strcpy(keybo_str,"ON");
		if(output_mode[k]==1)
		  strcpy(keybo_str,"OFF");
		if(output_mode[k]==0)
		  strcpy(keybo_str,"XOR");
		l=set_mode(keybo_str,out_icon[k].onstr);
		if(l)
		{
		  l--;
		  outportb(0x3f8,0x9b);
		  delay(5);
		  outportb(0x3f8,outputvo_tbl[k]);
		  delay(5);
		  outportb(0x3f8,l);
		  delay(5);
		}
	      }
	    }
	    k++;
	  }
	}
///////////////////////////////////////////////////////////
//       _spoke1(err_str2[i+disperr_cnt*16],5,4+i,15,bcolor);

	if(rxmod_buf==1)
	if(set_enable_f)
	{
	  for(i=0;i<16;i++)
	  {
	    if(mus.button==0x0004)
	    {
	      if(256<=mus.x && mus.x<376 )
	      if( 24+i*8<=mus.y && mus.y<32+i*8  )
	      {

		 clrscr();

		 if(disperr_cnt==2)
		 {
		   if(i<5)
		     sprintf(keybo_str,"%-6d",errdn[40+i]);
		   else
		     sprintf(keybo_str,"");
		 }
		 else
		 {
		   buf=float(errdn[i+disperr_cnt*16]);
		   buf=buf-2048.0;
		   buf=buf/2048.0*10.0 ;
		   if(buf>9.99)
		     buf=9.99;
		   if(buf< -9.99)
		     buf=-9.99;
		   sprintf(keybo_str,"%-6.2f",buf);
		 }

		 if(tube2)
		   buf=keybo(keybo_str,err_str2[i+disperr_cnt*16]);
		 else
		   buf=keybo(keybo_str,err_str1[i+disperr_cnt*16]);

		 buf=atof(keybo_str);
		 j=i+disperr_cnt*16;
		 if(j>=32)
		 {
		   j+=8;
		   errdn[j]=int(buf);
		 }
		 else
		 {
		   errdn[j]=int(buf*2048.0/10.0+2048.0);
		 }


		 disp_errstr();
		 disp_errset(0);
	      }
	    }
	  }
	}
///////////////////////////////////////////////////////////

      }
  if(rxmod_buf==0)
  {
    _spoke1(" 109/110 ",41,2,0,9);
    if(set_enable_f)
      _spoke1(" SET EN  ",51,2,0,5);
    else
      _spoke1(" SET DIS ",51,2,0,9);
  }
  if(rxmod_buf==1)
  {
    _spoke1(" RETURN  ",41,2,0,9);
    _spoke1("  NEXT   ",51,2,0,9);
    _spoke1(" SAVE ALL ",41,21,0,9);
  }
//  if(rxmod_buf==0)
  if(debug_f)
  {
    sprintf(str,"%-3d",mus.x);
    _spoke1(str,42,3,15,0);
    sprintf(str,"%-3d",mus.y);
    _spoke1(str,52,3,15,0);
    sprintf(str,"%-3d",debug);
    _spoke1(str,60,3,15,0);
  }

      rs232();
      if(rxmod_buf==0)
	disp_io();
      if(rxmod_buf==1)
	disp_errval();

      if(rxmod_buf==2)
      {
	outportb(0x3f8,0x49);       //$$
	errset=0;
      }
      if(rxmod_buf==3)
      {
	outportb(0x3f8,0x38);       //$$
	errset=0;
      }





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
	case F3:
	  outportb(0x3f8,0xa1);
	  errset=0;
	  break;
	case F4:
	  outportb(0x3f8,0xb2);
	  errset=0;
	  break;
	case F10:
	  outportb(0x3f8,0x5a);
	  errset=0;
	  break;
	case F9:
	  if(rxmod_buf==1)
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
  if(icon.flag!=0)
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
    y=i/6;
    x=i%6;
    x=x*10+1;
    y=y*2+4;
    dispicon(x,y,in_icon[i]);
    if(input_mode[i]==3)
      _spoke1("      ",x,y+1,15,0);
    else if(input_mode[i]==2)
      _spoke1("  ON  ",x,y+1,15,0);
    else if(input_mode[i]==1)
      _spoke1("  OFF  ",x,y+1,15,0);
    else if(input_mode[i]==0)
      _spoke1("  XOR  ",x,y+1,15,0);


  }
  else
  {
    y=(i-66)/2;
    x=(i-66)%2;
    x=x*10+61;
    y=y*2+2;
    dispicon(x,y,out_icon[i-66]);
    if(output_mode[i-66]==3)
      _spoke1("      ",x,y+1,15,0);
    else if(output_mode[i-66]==2)
      _spoke1("  ON  ",x,y+1,15,0);
    else if(output_mode[i-66]==1)
      _spoke1("  OFF  ",x,y+1,15,0);
    else if(output_mode[i-66]==0)
      _spoke1("  XOR  ",x,y+1,15,0);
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
//    temp1.i=2048;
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
  static int emu_cnt;
  int i,j,k,l;
  char str[20];
  unsigned char status,rxdata;
  emu_cnt++;
  if(emu_cnt>100)
    emu_cnt=0;


  status=inportb(0x3fd);
  if(emu_k)
  {
    status=0x01;
    if(emu_cnt==0)
      status|=0x04;
  }

    if(status&0x01)
    {
      rxdata=inportb(0x3f8);
      if(emu_k)
	rxdata=emutbl[emu_cnt];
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
	else if(rxdata==0x86)
	{
	  rxmod=3;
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
	    if(emu_k)
	      chksum=temp.i;
	    if(chksum==temp.i)
	    {
	      mod0_buf[4]=mod0_buf[4]^1;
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
	    if(emu_k)
	      chksum=temp.i;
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
	    if(emu_k)
	      chksum=temp.i;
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
	if(rxmod==3)
	{
	  if(rxcnt>26)
	    rxcnt=0;
	  mod3_buf[rxcnt]=rxdata;
	  rxcnt++;
	  if(rxcnt==26)
	  {
	    chksum=0;
	    for(i=0;i<24;i++)
	      chksum+=mod3_buf[i];
	    temp.a[0]=mod3_buf[24];
	    temp.a[1]=mod3_buf[25];
	    if(emu_k)
	      chksum=temp.i;
	    if(chksum==temp.i)
	    {
	      for(j=0;j<3;j++)
		for(i=0;i<8;i++)
	      {
		k=(mod3_buf[j*2]   >> i) & 1 ;
		l=(mod3_buf[j*2+1] >> i) & 1 ;
		output_mode[outputv_tbl[j*8+i]]=l*2+k;
	      }
	      for(j=0;j<9;j++)
		for(i=0;i<8;i++)
	      {
		k=(mod3_buf[6+j*2]   >> i) & 1 ;
		l=(mod3_buf[6+j*2+1] >> i) & 1 ;
		input_mode[inputv_tbl[j*8+i]]=l*2+k;
	      }
	      rxmod_buf=rxmod;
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
    j=outputv_tbl[i];
    if (mod0_buf[i/8] & bit_trans[i%8])
      out_icon[j].flag=1;
    else
      out_icon[j].flag=0;
  }
}

void transfer_in()
{
  static  unsigned char ss[9];
  unsigned char xx[9];
  xx[0]=mod0_buf[3]^ss[0];
  xx[1]=mod0_buf[4]^ss[1];
  xx[2]=mod0_buf[5]^ss[2];
  xx[3]=mod0_buf[6]^ss[3];
  xx[4]=mod0_buf[7]^ss[4];
  xx[5]=mod0_buf[8]^ss[5];
  xx[6]=mod0_buf[9]^ss[6];
  xx[7]=mod0_buf[10]^ss[7];
  xx[8]=mod0_buf[11]^ss[8];

  ss[0]=mod0_buf[3];
  ss[1]=mod0_buf[4];
  ss[2]=mod0_buf[5];
  ss[3]=mod0_buf[6];
  ss[4]=mod0_buf[7];
  ss[5]=mod0_buf[8];
  ss[6]=mod0_buf[9];
  ss[7]=mod0_buf[10];
  ss[8]=mod0_buf[11];


  int i,j;
  for(i=0;i<72;i++)
  {
    j=inputv_tbl[i];
    if(j==66)
      continue;
    if (mod0_buf[i/8+3] & bit_trans[i%8])
      in_icon[j].flag=1;
    else
      in_icon[j].flag=0;
  }
  for(i=0;i<56;i++)
  {
    if(xx[i/8] & bit_trans[i%8])
    {
      inchg=i;
      if(ss[i/8] & bit_trans[i%8])
	incolor=1;
      else
	incolor=0;
    }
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
  _spoke1(str,5,2,15,0);
  timer.a[0]=mod0_buf[16];
  timer.a[1]=mod0_buf[17];
  sprintf(str,"T-U23=%-6d",timer.i);
  _spoke1(str,16,2,15,0);
  timer.a[0]=mod0_buf[22];
  timer.a[1]=mod0_buf[23];
  sprintf(str,"T-U27=%-6d",timer.i);
  _spoke1(str,27,2,15,0);
  timer.a[0]=mod0_buf[18];
  timer.a[1]=mod0_buf[19];
  sprintf(str,"T-U25=%-6d",timer.i);
  _spoke1(str,5,3,15,0);
  timer.a[0]=mod0_buf[20];
  timer.a[1]=mod0_buf[21];
  sprintf(str,"T-U24=%-6d",timer.i);
  _spoke1(str,16,3,15,0);

  color=15;
  i=0;
  if(mod0_buf[12]&0x01)
  {
    i=1;
    color=3;
  }
  sprintf(str,"G=%d",i);
  _spoke1(str,27,3,color,0);

  color=15;
  i=0;
  if(mod0_buf[12]&0x02)
  {
    i=1;
    color=3;
  }
  sprintf(str,"TOT=%d",i);
  _spoke1(str,31,3,color,0);

  tube2=0;
  if(mod0_buf[12]&0x04)
  tube2=1;






  tt++;
  if(tt>=100)
  tt=0;
  sprintf(str,"%-2d",tt);
  _spoke1(str,2,2,15,0);

  if(incolor)
    color=15;
  else
    color=3;
  sprintf(str,"%-2d",inchg+1);
  _spoke1(str,2,3,color,0);


//  sprintf(str,"%-2d",debug);
//  _spoke1(str,42,3,color,0);

//  sprintf(str,"%-3d",mus.x);
//  _spoke1(str,42,2,color,0);

//  sprintf(str,"%-3d",mus.y);
//  _spoke1(str,52,2,color,0);


}




void disp_errstr()
{
  int i,bcolor;
  for(i=0;i<16;i++)
  {
     if(i%2)
      bcolor=1;
     else
      bcolor=8;
     if(tube2)
       _spoke1(err_str2[i+disperr_cnt*16],5,4+i,15,bcolor);
     else
       _spoke1(err_str1[i+disperr_cnt*16],5,4+i,15,bcolor);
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
     if(i%2)
      color=1;
     else
      color=8;

     if(disperr_cnt==2)
     {
       if(i<5)
	 sprintf(str,"SET=  %-6d    ",errdn[40+i]);
       else
	 sprintf(str,"                ");
       _spoke1(str,33,4+i,14,color);
     }
     else
     {
       buf=float(errdn[i+disperr_cnt*16]);
       buf=buf-2048.0;
       buf=buf/2048.0*10.0 ;
       if(buf>9.99)
	 buf=9.99;
       if(buf< -9.99)
	 buf=-9.99;
       sprintf(str,"SET=    %6.2f ",buf);
       _spoke1(str,33,4+i,14,color);
     }
  }
/*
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
     if(buf>9.9)
       buf=9.9;
     if(buf< -9.9)
       buf=-9.9;
     sprintf(str,"2: %4.1f",buf);
     _spoke1(str,52,4+i,10,color);
  }
*/
//  for(i=0;i<5;i++)
//  {
//     j++;
//     if(j==set)
//       color=1;
//     else
//       color=0;
//     sprintf(str,"TIM LIM=%-6d",errdn[40+i]);
//     _spoke1(str,40,3+i+17,15,color);
//  }
}

void disp_errval()
{
  static int icnt=0;
  char str[20];
  int color,j,i,bcolor;
  float buf;
  icnt++;
  if(icnt>=16)
   icnt=0;
  i=icnt+disperr_cnt*16;

  j=errval[32];
  if(i>=16)
    j=errval[33];
  if((i/8)&1)
    j=j>>8;
  j=j&0x00ff;
  color=10;
  if(j & bit_trans[i%8] )
    color=13;

     if(icnt%2)
      bcolor=1;
     else
      bcolor=8;

  if(disperr_cnt==2)
  {
    sprintf(str,"                   ",buf);
    _spoke1(str,50,4+icnt,color,bcolor);
  }
  else
  {
    buf=float(errval[i]);
    buf=buf-2048.0;
    buf=buf/2048.0*10.0;
    sprintf(str,"   VALUE= %6.2f V ",buf);
    _spoke1(str,50,4+icnt,color,bcolor);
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
		  if(!first)
		  {
		    i=0;
		    color_file_name[i]='\0';
		  }
		  first=1;
		  buf=strlen(color_file_name);
		  if(buf>=5)
		    break;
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

int keybo(char* value,char *title)
{
   int x,y,dx,dy,len,i,j;
   union KB key;
   char vstr[40];
   char str[40];
   char sbuf[40];
   keybo_start_f=1;
   strcpy(vstr,value);

   _spoke1("                                         ",20,4,15,0);
   _spoke1("                                         ",20,5,15,0);
   _spoke1("                                         ",20,6,15,0);
   _spoke1("                                         ",20,7,15,0);
   _spoke1("                                         ",20,8,15,0);
   _spoke1("                                         ",20,9,15,0);
   _spoke1("                                         ",20,10,15,0);
   _spoke1("                                         ",20,11,15,0);
   _spoke1("                                         ",20,12,15,0);
   _spoke1("                                         ",20,13,15,0);
   _spoke1("                                         ",20,14,15,0);
   _spoke1("                                         ",20,15,15,0);
   _spoke1("                                         ",20,16,15,0);
   _spoke1("                                         ",20,17,15,0);
   _spoke1("                                         ",20,18,15,0);
   _spoke1("                                         ",20,19,15,0);
   _spoke1("                                         ",20,20,15,0);
   _spoke1("                                         ",20,21,15,0);
   _spoke1("                                         ",20,22,15,0);

   _spoke1("                                       ",21,5,15,1);
   _spoke1("                                       ",21,6,15,1);
   _spoke1("                                       ",21,7,15,1);
   _spoke1("                                       ",21,8,15,1);
   _spoke1("                                       ",21,9,15,1);
   _spoke1("                                       ",21,10,15,1);
   _spoke1("                                       ",21,11,15,1);
   _spoke1("                                       ",21,12,15,1);
   _spoke1("                                       ",21,13,15,1);
   _spoke1("                                       ",21,14,15,1);
   _spoke1("                                       ",21,15,15,1);
   _spoke1("                                       ",21,16,15,1);
   _spoke1("                                       ",21,17,15,1);
   _spoke1("                                       ",21,18,15,1);
   _spoke1("                                       ",21,19,15,1);
   _spoke1("                                       ",21,20,15,1);
   _spoke1("                                       ",21,21,15,1);
   _spoke1("                                       ",21,22,15,1);

   _spoke1(title,24,6,15,1);


   _spoke1("                                 ",24,7,15,0);
   _spoke1("                                 ",24,8,15,0);
   _spoke1("                                 ",24,9,15,0);








    x=24;dx=7;y=11,dy=4;
   _spoke1("     ",x+dx*0,y+dy*0+0,15,3);
   _spoke1("  7  ",x+dx*0,y+dy*0+1,15,3);
   _spoke1("     ",x+dx*0,y+dy*0+2,15,3);

   _spoke1("     ",x+dx*0,y+dy*1+0,15,3);
   _spoke1("  4  ",x+dx*0,y+dy*1+1,15,3);
   _spoke1("     ",x+dx*0,y+dy*1+2,15,3);

   _spoke1("     ",x+dx*0,y+dy*2+0,15,3);
   _spoke1("  1  ",x+dx*0,y+dy*2+1,15,3);
   _spoke1("     ",x+dx*0,y+dy*2+2,15,3);

   _spoke1("     ",x+dx*1,y+dy*0+0,15,3);
   _spoke1("  8  ",x+dx*1,y+dy*0+1,15,3);
   _spoke1("     ",x+dx*1,y+dy*0+2,15,3);

   _spoke1("     ",x+dx*1,y+dy*1+0,15,3);
   _spoke1("  5  ",x+dx*1,y+dy*1+1,15,3);
   _spoke1("     ",x+dx*1,y+dy*1+2,15,3);

   _spoke1("     ",x+dx*1,y+dy*2+0,15,3);
   _spoke1("  2  ",x+dx*1,y+dy*2+1,15,3);
   _spoke1("     ",x+dx*1,y+dy*2+2,15,3);

   _spoke1("     ",x+dx*2,y+dy*0+0,15,3);
   _spoke1("  9  ",x+dx*2,y+dy*0+1,15,3);
   _spoke1("     ",x+dx*2,y+dy*0+2,15,3);

   _spoke1("     ",x+dx*2,y+dy*1+0,15,3);
   _spoke1("  6  ",x+dx*2,y+dy*1+1,15,3);
   _spoke1("     ",x+dx*2,y+dy*1+2,15,3);

   _spoke1("     ",x+dx*2,y+dy*2+0,15,3);
   _spoke1("  3  ",x+dx*2,y+dy*2+1,15,3);
   _spoke1("     ",x+dx*2,y+dy*2+2,15,3);

   _spoke1("     ",x+dx*3,y+dy*0+0,15,3);
   _spoke1("  0  ",x+dx*3,y+dy*0+1,15,3);
   _spoke1("     ",x+dx*3,y+dy*0+2,15,3);

   _spoke1("     ",x+dx*3,y+dy*1+0,15,3);
   _spoke1("  .  ",x+dx*3,y+dy*1+1,15,3);
   _spoke1("     ",x+dx*3,y+dy*1+2,15,3);

   _spoke1("     ",x+dx*3,y+dy*2+0,15,3);
   _spoke1(" ESC ",x+dx*3,y+dy*2+1,15,3);
   _spoke1("     ",x+dx*3,y+dy*2+2,15,3);

   _spoke1("     ",x+dx*4,y+dy*0+0,15,3);
   _spoke1(" +/- ",x+dx*4,y+dy*0+1,15,3);
   _spoke1("     ",x+dx*4,y+dy*0+2,15,3);

   _spoke1("     ",x+dx*4,y+dy*1+0,15,3);
   _spoke1(" CLR ",x+dx*4,y+dy*1+1,15,3);
   _spoke1("     ",x+dx*4,y+dy*1+2,15,3);

   _spoke1("     ",x+dx*4,y+dy*2+0,15,3);
   _spoke1(" ENT ",x+dx*4,y+dy*2+1,15,3);
   _spoke1("     ",x+dx*4,y+dy*2+2,15,3);


   _spoke1("                                 ",24,8,15,0);
   _spoke1(vstr,25,8,15,2);


   while(1)
   {
     if(keybo_strchg_f)
     {
       _spoke1("                                 ",24,8,15,0);
       keybo_strchg_f=0;
       if(keybo_start_f)
	 _spoke1(vstr,25,8,15,2);
       else
	 _spoke1(vstr,25,8,15,0);
     }
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }

    if(Get_Mouse(&mus))
    {
	if(mus.button==0x0004)
	if(184<=mus.x && mus.x<224 )
	if( 80<=mus.y && mus.y<104 )
	{
	  key.ch[0]='7';
	}

	if(mus.button==0x0004)
	if(184<=mus.x && mus.x<224 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]='4';
	}

	if(mus.button==0x0004)
	if(184<=mus.x && mus.x<224 )
	if(144<=mus.y && mus.y<168 )
	{
	  key.ch[0]='1';
	}


	if(mus.button==0x0004)
	if(240<=mus.x && mus.x<280 )
	if( 80<=mus.y && mus.y<104 )
	{
	  key.ch[0]='8';
	}

	if(mus.button==0x0004)
	if(240<=mus.x && mus.x<280 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]='5';
	}

	if(mus.button==0x0004)
	if(240<=mus.x && mus.x<280 )
	if(144<=mus.y && mus.y<168 )
	{
	  key.ch[0]='2';
	}

	if(mus.button==0x0004)
	if(296<=mus.x && mus.x<336 )
	if( 80<=mus.y && mus.y<104 )
	{
	  key.ch[0]='9';
	}

	if(mus.button==0x0004)
	if(296<=mus.x && mus.x<336 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]='6';
	}

	if(mus.button==0x0004)
	if(296<=mus.x && mus.x<336 )
	if(144<=mus.y && mus.y<168 )
	{
	  key.ch[0]='3';
	}

	if(mus.button==0x0004)
	if(352<=mus.x && mus.x<392 )
	if( 80<=mus.y && mus.y<104 )
	{
	  key.ch[0]='0';
	}

	if(mus.button==0x0004)
	if(352<=mus.x && mus.x<392 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]='.';
	}

	if(mus.button==0x0004)
	if(352<=mus.x && mus.x<392 )
	if(144<=mus.y && mus.y<168 )
	{
	  key.ch[0]=ESC ;
	}

	if(mus.button==0x0004)
	if(408<=mus.x && mus.x<448 )
	if( 80<=mus.y && mus.y<104 )
	{
	  key.ch[1]=DEL;
	}

	if(mus.button==0x0004)
	if(408<=mus.x && mus.x<448 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[1]=INS;
	}

	if(mus.button==0x0004)
	if(408<=mus.x && mus.x<448 )
	if(144<=mus.y && mus.y<168 )
	{
	  key.ch[0]=CR ;
	}

    }
    if(debug_f)
    {
      sprintf(str,"%-3d",mus.x);
      _spoke1(str,42,3,15,0);
      sprintf(str,"%-3d",mus.y);
      _spoke1(str,52,3,15,0);
      sprintf(str,"%-3d",debug);
      _spoke1(str,60,3,15,0);
    }


     if(key.ch[0])
     {
       switch(key.ch[0])
       {
	 case CR:
	   for(i=0;i<18;i++)
	     _spoke1("                                       ",21,5+i,15,0);
	   strcpy(value,vstr);
	   Get_Mouse(&mus);
	   return 1;
	 case ESC:
	   for(i=0;i<18;i++)
	     _spoke1("                                       ",21,5+i,15,0);
	   Get_Mouse(&mus);
	   return 0;
	 case BS:
	   break;
	 case '1':
	   insv("1",vstr);
	   break;
	 case '2':
	   insv("2",vstr);
	   break;
	 case '3':
	   insv("3",vstr);
	   break;
	 case '4':
	   insv("4",vstr);
	   break;
	 case '5':
	   insv("5",vstr);
	   break;
	 case '6':
	   insv("6",vstr);
	   break;
	 case '7':
	   insv("7",vstr);
	   break;
	 case '8':
	   insv("8",vstr);
	   break;
	 case '9':
	   insv("9",vstr);
	   break;
	 case '0':
	   insv("0",vstr);
	   break;
	 case '.':
	   insv(".",vstr);
	   break;

	 default:
	   break;

       }
     }
     else
     {
       switch (key.ch[1])
       {
	 case LEFT:
	   break;
	 case RIGHT:
	   break;
	 case INS:
	     strcpy(vstr,"");
	     keybo_strchg_f=1;
	     keybo_start_f=0;
	   break;
	 case DEL:          //backspace
	    if(strlen(vstr))
	    {
	      if(vstr[0]=='-')
	      {
		j=strlen(vstr);
		for(i=0;i<j;i++)
		  vstr[i]=vstr[i+1];
	      }
	      else
	      {
		strcpy(sbuf,"-");
		strcat(sbuf,vstr);
		strcpy(vstr,sbuf);
	      }
	      keybo_strchg_f=1;
	      keybo_start_f=0;
	    }
	    break;
	 default:
	   break;
       }
     }
   }
}


void insv(char* ch,char* str)
{
   if(keybo_start_f==1)
     strcpy(str,"");
   strcat(str,ch);
   keybo_strchg_f=1;
   keybo_start_f=0;
}





int set_mode(char* value,char *title)
{
   int x,y,dx,dy,len,i,j,yy;
   union KB key;
   char vstr[40];
   char str[40];
   strcpy(vstr,value);
   yy=4;
   _spoke1("                                         ",20,4+yy,15,0);
   _spoke1("                                         ",20,5+yy,15,0);
   _spoke1("                                         ",20,6+yy,15,0);
   _spoke1("                                         ",20,7+yy,15,0);
   _spoke1("                                         ",20,8+yy,15,0);
   _spoke1("                                         ",20,9+yy,15,0);
   _spoke1("                                         ",20,10+yy,15,0);
   _spoke1("                                         ",20,11+yy,15,0);
   _spoke1("                                         ",20,12+yy,15,0);
   _spoke1("                                         ",20,13+yy,15,0);
   _spoke1("                                         ",20,14+yy,15,0);
//   _spoke1("                                         ",20,15,15,0);
//   _spoke1("                                         ",20,16,15,0);
//   _spoke1("                                         ",20,17,15,0);
//   _spoke1("                                         ",20,18,15,0);
//   _spoke1("                                         ",20,19,15,0);
//   _spoke1("                                         ",20,20,15,0);
//   _spoke1("                                         ",20,21,15,0);
//   _spoke1("                                         ",20,22,15,0);

   _spoke1("                                       ",21,5+yy,15,1);
   _spoke1("                                       ",21,6+yy,15,1);
   _spoke1("                                       ",21,7+yy,15,1);
   _spoke1("                                       ",21,8+yy,15,1);
   _spoke1("                                       ",21,9+yy,15,1);
   _spoke1("                                       ",21,10+yy,15,1);
   _spoke1("                                       ",21,11+yy,15,1);
   _spoke1("                                       ",21,12+yy,15,1);
   _spoke1("                                       ",21,13+yy,15,1);
   _spoke1("                                       ",21,14+yy,15,1);
//   _spoke1("                                       ",21,15,15,1);
//   _spoke1("                                       ",21,16,15,1);
//   _spoke1("                                       ",21,17,15,1);
//   _spoke1("                                       ",21,18,15,1);
//   _spoke1("                                       ",21,19,15,1);
//   _spoke1("                                       ",21,20,15,1);
//   _spoke1("                                       ",21,21,15,1);
//   _spoke1("                                       ",21,22,15,1);

   _spoke1(title,24,6+yy,15,1);


   _spoke1("                                 ",24,7+yy,15,0);
   _spoke1("                                 ",24,8+yy,15,0);
   _spoke1("                                 ",24,9+yy,15,0);








    x=24;dx=7;y=11,dy=4;
   _spoke1("     ",x+dx*0,y+dy*0+0+yy,15,3);
   _spoke1(" NOR ",x+dx*0,y+dy*0+1+yy,15,3);
   _spoke1("     ",x+dx*0,y+dy*0+2+yy,15,3);

   _spoke1("     ",x+dx*1,y+dy*0+0+yy,15,3);
   _spoke1(" ON  ",x+dx*1,y+dy*0+1+yy,15,3);
   _spoke1("     ",x+dx*1,y+dy*0+2+yy,15,3);

   _spoke1("     ",x+dx*2,y+dy*0+0+yy,15,3);
   _spoke1(" OFF ",x+dx*2,y+dy*0+1+yy,15,3);
   _spoke1("     ",x+dx*2,y+dy*0+2+yy,15,3);

   _spoke1("     ",x+dx*3,y+dy*0+0+yy,15,3);
   _spoke1(" XOR ",x+dx*3,y+dy*0+1+yy,15,3);
   _spoke1("     ",x+dx*3,y+dy*0+2+yy,15,3);

   _spoke1("     ",x+dx*4,y+dy*0+0+yy,15,3);
   _spoke1(" ESC ",x+dx*4,y+dy*0+1+yy,15,3);
   _spoke1("     ",x+dx*4,y+dy*0+2+yy,15,3);


   _spoke1(vstr,25,8+yy,15,0);


   while(1)
   {
     if(keybo_strchg_f)
     {
       _spoke1("                                 ",24,8+yy,15,0);
       keybo_strchg_f=0;
       if(keybo_start_f)
	 _spoke1(vstr,25,8+yy,15,2);
       else
	 _spoke1(vstr,25,8+yy,15,0);
     }
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }

    if(Get_Mouse(&mus))
    {
	if(mus.button==0x0004)
	if(184<=mus.x && mus.x<224 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]=F1;
	}


	if(mus.button==0x0004)
	if(240<=mus.x && mus.x<280 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]=F2;
	}

	if(mus.button==0x0004)
	if(296<=mus.x && mus.x<336 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]=F3;
	}

	if(mus.button==0x0004)
	if(352<=mus.x && mus.x<392 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]=F4;
	}

	if(mus.button==0x0004)
	if(408<=mus.x && mus.x<448 )
	if(112<=mus.y && mus.y<136 )
	{
	  key.ch[0]=ESC;
	}


    }
    if(debug_f)
    {
      sprintf(str,"%-3d",mus.x);
      _spoke1(str,42,3,15,0);
      sprintf(str,"%-3d",mus.y);
      _spoke1(str,52,3,15,0);
      sprintf(str,"%-3d",debug);
      _spoke1(str,60,3,15,0);
    }


     if(key.ch[0])
     {
       switch(key.ch[0])
       {
	 case ESC:
	   for(i=0;i<12;i++)
	     _spoke1("                                       ",21,5+i+yy,15,0);
	   Get_Mouse(&mus);
	   return 0;
	 case F4:
	   for(i=0;i<12;i++)
	     _spoke1("                                       ",21,5+i+yy,15,0);
	   Get_Mouse(&mus);
	   return 1;
	 case F3:
	   for(i=0;i<12;i++)
	     _spoke1("                                       ",21,5+i+yy,15,0);
	   Get_Mouse(&mus);
	   return 2;
	 case F2:
	   for(i=0;i<12;i++)
	     _spoke1("                                       ",21,5+i+yy,15,0);
	   Get_Mouse(&mus);
	   return 3;
	 case F1:
	   for(i=0;i<12;i++)
	     _spoke1("                                       ",21,5+i+yy,15,0);
	   Get_Mouse(&mus);
	   return 4;
	 default:
	   break;

       }
     }
     else
     {
       switch (key.ch[1])
       {
	 case LEFT:
	   break;
	 case RIGHT:
	   break;
	 case INS:
	   break;
	 case DEL:          //backspace
	 default:
	   break;
       }
     }
   }
}






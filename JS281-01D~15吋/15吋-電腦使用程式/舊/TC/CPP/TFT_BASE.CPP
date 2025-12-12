#include "fileh.h"
#include "grap.h"
#include <math.h>
#define timerI 0x1c
#define com4I 0x0c
#define TXMODE 0                  //0:ATBM   1:TX   2:ESE
#define CHINESE 0
#define PRESS_CNT_VALUE 200
#define PARAMETER_X 10
#define PARAMETER_Y 200
#define BUT_NO 60

typedef struct segment{            //表頭
	int locx;                  //x 的位置
	int locy;                  //y 的位置
	int fcolor;                //數字顏色
	int bcolor;                //表頭背景顏色
	int ebcolor;               //警示時背景顏色
	int efcolor;               //警示時數字顏色
	float scal;                //表頭大小(1~4)
	int point;                 //小數點位置
	int byte;                  //數字個數(最多4位)
	int solid;                 //1:實心字;0:空心字
	int fmcolor;               //表頭外框顏色
	int first;                 //0:表頭第一次畫
	int numbuf[5];             //記錄每一位數字
	int firstp;                //0:小數點第一次畫
	int errbuf;                //警示比對的旗標(0:表無警示)
	} SEGMENT;

int debug=0,seg_no=0, seg_no1=0,seg_no1_old=-1,first_p=1,first_pp=0;
int base_title=0,p_flag=0;
typedef struct elodata{           //觸控面板
	unsigned char id0;        //(1個byte)
	unsigned char id1;
	unsigned char mode;
	int x;                    //(2個byte)
	int y;
	int z;
	char reserve;
	} ELODATA;

union ELO {                             //同位址設定
	    unsigned char a[10];        //bytes 轉換成 elodata
	    ELODATA b;
	  };

typedef struct button{              //按鈕
	int locx;                   //x位置
	int locy;                   //y位置
	int lcolor;                 //框線的顏色
	int color0;                 //左上區域的顏色
	int color1;                 //中間正面的顏色
	int color2;                 //右下區域的顏色
	int hlen;                   //按鈕的寬度
	int vlen;                   //按鈕的高度
	int offsetx;                //橫向邊寬
	int offsety;                //縱向邊寬
	int statue;                 //1:按下;0:放開
	char str0[20];              //按鈕字串0
	char str1[20];              //按鈕字串1
	int tcolor;                 //字串顏色
	int str_cnt;                //字串顯示方式(0~5)
	} BUTTON;

typedef struct led{                //燈泡及led
	int rad;                   //半徑
	int color_on;              //ON的顏色
	int color_off;             //OFF的顏色
	int statue;                //狀態旗標
	} LED;

union TEMP                        //同位址設定
   {
     unsigned char a[2];          //2個字串(bytes)
     unsigned int i;              //2個bytes
   };
int rxcnt,chksum;
int status_cnt,status_temp=-1;
unsigned char rxbuf[100];
int a109_v[18];
char a109_dv[18][10]={"[ 5.20V]",
		      "[ 5.90V]",
		      "[ 4.35V]",
		      "[ 4.00V]",
		      "[ 5.30V]",
		      "[ 4.85V]",
		      "[ 4.40V]",
		      "[ 1.50V]",
		      "[ 2.90V]",
		      "[ 6.00V]",
		      "[ 4.70V]",
		      "[ 2.50V]",
		      "[ 1.97V]",
		      "[10.50V]",
		      "[-7.00V]",
		      "[ 6.30V]",
		      "[ 1.95V]",
		      "[ 1.80V]" };

char a109_n[18][40]={"PEAK CATHODE CURRENT",
		     "AVE. BODY CURRENT",
		     "WIDE PULSE WIDTH",
		     "LOW BIAS VOLTAGE",
		     "HVPS HIGH",
		     "HVPS OVER CURRENT",
		     "HVPS LOW",
		     "PEAK BODY CURRENT",
		     "WINDOW ARC",
		     "EXCESS DUTY CYCLE",
		     "HIGH REF. POWER",
		     "VAC-ION CURRENT   ",
		     "+5V LVPS",
		     "+25V LVPS",
		     "-15V LVPS",
		     "+15V LVPS",
		     "RADIATION",
		     "STANDBY" };

int a109_lo[18]={0,1,2,2,5,1,6,1,5,1,2,2,6,5,5,5,5,6};

char teststr[][20]={  "檢修步驟:",
		      "測  試  中 .....",
		      "測  試  成  功 ",
		      "測  試  失  敗" };


long doc_offset[50];

char bit_trans[8]={ 1,2,4,8,16,32,64,128 };    //位元轉換對照表

char disp_trans[12]={ 0x3f,0x06,0x5b,0x4f,     //數值對換成要顯示的8個bits
		      0x66,0x6d,0x7d,0x27,
		      0x7f,0x6f,0x00,0x40 };           //10:全都不畫；11:畫－

char ledstr[][20]={               //每個led均有兩串字
	      "ON","",
	      "READY","",
	      "ON","",
	      "ENABLE","",
	      "ON","",

	      "FAULT","",
	      "CROWBAR","FIRED",
	      "HI-ION","CURRENT",
	      "RADIATION","ON",

	      "RF TEST","LOAD",
	      "DOOR","INTLK",
	      "EXT","INTLK",
	      "SUB SYS","NORMAL",
	      "COOLING","NORMAL",

	      "TWT","ARC",
	      "AVG BODY","CURRENT",
	      "PULSE","WIDTH",
	      "","BIAS",
	      "HV","HIGHT",

	      "HVPS","OVER CURRENT",

	      "HV","LOW",
	      "PK BODY","CURRENT",
	      "WINDOW","ARC",
	      "DUTY","CYCLE",
	      "HIGH","VSWR",
	      "VAC-ION","CURRENT"};

char data_base[10][100];
char base_hvps[][100]={
"HV ON後 高壓不穩。",
"HV ON後 突然發生巨響且當機。",
"HV ON時 crowbar fired over pulse width燈亮，無法上高壓。",
"HV ON時 出現HV low且有跳火聲。",
"HV ON時 有HV low現象且有口哨聲。"};

char base_clm[][100]={
"POWER ON後 所有指示燈均不亮。",
"當pulsewidth limit在工作中時，仍有over pulsewidth現象。",
"上高壓時 無法pulsing on。",
"PWM工作異常且聞巨響當機。",
"發射機發射中面板顯示燈突然全熄滅。",
"HV ON或PULSING ON後A1 inverter breaker跳開。",
"遙控輻射時 有over pulsewidth現象。"};

char base_fpa[][100]={
"bias及filment電壓不夠。",
"POWER ON或RADIATION時bias有誤且燈絲電壓不穩。",
"集極電壓上升時會產生crowbar fired。",
"TWT driver F12燈亮。",
"上高壓後 beam電壓和collector電壓均無。",
"無法上高壓且spark gap跳火。",
"PULSING ON時，導波管有WINDOW ARC無法輻射。"};

char base_sys[][100]={
"高壓下因凝結水當機。"};

char base_else[][100]={
"電支與ECS連線時 導波管會出聲響且當機。",
"開機時 於main breaker按下CB1時 聞到焦味。",
"開啟A1配電斷路器開關後 聞到焦味。"
};

#if CHINESE == 1
char meter_adj[22][20]={                      //表頭名稱
"    集束電壓    ","    集極電壓    ","  峰值集束電流  ","   峰值體電流   ",
"   調節器電壓   ","  轉換電源電壓  ","    螺管電壓    ","  真空離子電壓  ",
"  轉換電源電流  ","    螺管電流    ","  真空離子電流  ","  +5V 直流電源  ",
"  +15V直流電源  ","  -15V直流電源 ","  +25V直流電源  "," 峰值集束電流2 ",
"   峰值體電流2  ","   螺管電壓2   ","    螺管電流2   "," 真空離子電壓2 ",
"  真空離子電流2 ",""};
#else
char meter_adj[22][20]={                      //表頭名稱
"  BEAM VOLTAGE  ","  COLL VOLTAGE  ","   PEAK BEAM I  ","  PEAK BODY I   ",
"  REG. VOLTAGE  "," HVPS INVERTER V","   SOLENOID V   ","   VAC-ION V    ",
" HVPS INVERTER I","    SOLENOID I  ","    VAC-ION I   ","    +5V P.S.    ",
"    +15V P.S.   ","    -15V P.S.   ","    +25V P.S.   ","  PEAK BEAM I2  ",
"  PEAK BODY I2  ","   SOLENOID V2  ","   SOLENOID I2  ","   VAC-ION V2   ",
"   VAC-ION I2   ",""};
#endif

#if TXMODE == 1                            //TX

char inputstr[][10]={                      //A101輸入群組名稱
  "EXT INT1","EXT INT2","BSC EN"  ,"CB RDY"  ,"SOL PS1" ,"SOL PS2" ,
  "NOT FLT" ,"LOAD"    ,"ANT"     ,"ION PS2" ,"BIAS 1"  ,"BIAS 2"  ,
  "SPARE"   ,"SPARE"   ,"RAD ON"  ,"C/M DI"  ,"SPARE DI","ION PS1" ,
  "GR PS2"  ,"BVR1 RDY","BVR2 RDY","BVR AF"  ,"TWT DI"  ,"SIDE DI" ,
  "+25V PS" ,"+15V PS" ,"GR PS1"  ,"CAB AF"  ,"TWT1 AF" ,"TWT2 AF" ,
  "PLS INH" ,"+5V PS"  ,"-15V PS" ,"SOL WF"  ,"SPARE"   ,"HV SW"   ,
  "REM RST" ,"RF LOAD" ,"HV INH"  ,"TWT2 WF" ,"MW WF"   ,"HV2 WF"  ,
  "NORMAL"  ,"BAT SHRT","LOC REST","HVPS AT" ,"HV1 WF"  ,"TWT1 WF" ,
  "REMOTE"  ,"KA MODE" ,"STANDBY" ,"WT"      ,"TWT AT"  ,"INV AT"  ,
  "HV OFF"  ,"PLS ON"  ,"PLS OFF" ,"HV LOW"  ,"HV HI"   ,"WG PRES" ,
  "PWR ON"  ,"PWR OFF" ,"HV ON"   ,"CB FIRD" ,"ION I1"  ,"ION I2"  };

char testm_str[34][10]={                   //自測項目名稱
  "+5V PS"  ,"-15V PS" ,"+25V PS" ,"+15V PS" ,                           //4
  "HV1 WF"  ,"TWT1 WF" ,"TWT2 WF" ,"MW WF"   ,"HV2 WF"  ,"SOL WF"  ,     //6
  "CAB AF"  ,"TWT1 AF" ,"TWT2 AF" ,"BVR AF"  ,                           //4
  "TWT DI"  ,"SIDE DI" ,"C/M DI"  ,                                      //3
  "WT"      ,"TWT AT"  ,"INV AT"  ,"HVPS AT" ,                           //4
  "ION PS1" ,"ION PS2" ,"BIAS 1"  ,"BIAS 2"  ,
  "SOL PS1" ,"SOL PS2" ,"ION I1"  ,"ION I2"  ,                           //8
  "BVR1 RDY","BVR2 RDY","CB RDY"  ,"WG PRES" ,"HV SW"  };                //5

int testm_strcnt[8]={ 0,4,10,14,17,21,29,34 };          //每行頭一個編號

int testmvb[34];
int testmvb_k[34]={  0,0,0,0,            //對錯比對表
		     0,0,0,0,0,0,        //0:應該亮  1:應該滅
		     0,0,0,0,
		     0,0,0,
		     0,0,0,0,
		     0,0,1,1,0,0,0,0,
		     0,0,0,0,0   };
#define TEST_NO 34                      //測試項目總數

int input_red[7]={ 10,11,30,38,57,58,63 };         //A101 輸入紅燈的位置
#define RED_LED 7                                  //A101 輸入紅燈的總數

#elif TXMODE == 0                                  //ATBM

char inputstr[][10]={
  "EXT INT1" ,"EXT INT2" ,"BSC EN"  ,"CB RDY"  ,"LV SW"   ,"SOL"    ,
  "NOT FLT"  ,"LOAD"     ,"ANT"     ,"ION PS"  ,"FIL"     ,"BIAS"   ,
  "SUB SP1"  ,"SUB SP2"  ,"RAD ON"  ,"PA DIL"  ,"PA DIR"  ,"HV SW"  ,
  "GRID"     ,"HVC SP"   ,"HVC"     ,"HVC AF"  ,"HV DIL"  ,"HV DIR" ,
  "+24V PS"  ,"+15V PS"  ,"GRID PS" ,"HVUP AF" ,"HVDN AF" ,"TWT AF" ,
  "PLS INH"  ,"+5V PS"   ,"-15V PS" ,"SCR WF"  ,"SAF"     ,"PA HUM" ,
  "REM RST"  ,"RF LOAD"  ,"HV INH"  ,"TWT WF"  ,"MW WF"   ,"BK WF"  ,
  "NORMAL"   ,"BAT SHRT" ,"LOC RST" ,"HV AT"   ,"XFMR WF" ,"CHK WF" ,
  "REMOTE"   ,"KA MODE"  ,"STANDBY" ,"WT"      ,"HV HUM"  ,"PA AT"  ,
  "HV OFF"   ,"PLS ON"   ,"PLS OFF" ,"HV LOW"  ,"HV HI"   ,"WG PRES",
  "PWR ON"   ,"PWR OFF"  ,"HV ON"   ,"CB FIRD" ,"ION I SP","ION I"  };

char testm_str[34][10]={
  "+5V PS"  ,"-15V PS"  ,"+25V PS" ,"+15V PS",                       //4
  "XFMR WF" ,"CHK WF"   ,"TWT WF"  ,"MW WF"  ,"BK WF"  ,"SCR WF",    //6
  "SAF"     ,"HVUP AF"  ,"HVDN AF" ,"TWT AF" , "HVC AF",             //5
  "HV DIL"  ,"HV DIR"   ,"PA DIL"  ,"PA DIL" ,                       //4
  "WT"      ,"HV HUM"   ,"PA AT"   ,"HV AT"  , "PA HUM",             //5
  "ION PS1" ,"FIL(5min)","BIAS"    ,"SOL PS" ,"ION I"  ,             //5
  "HVC"     ,"CB RDY"   ,"WG PRES" ,"HV SW"  ,"LV SW"   };           //5

int testm_strcnt[8]={ 0,4,10,15,19,24,29,34 };

int testmvb[34];
int testmvb_k[34]={  0,0,0,0,
		     0,0,0,0,0,0,
		     0,0,0,0,0,
		     0,0,0,0,
		     0,0,0,0,0,
		     0,0,1,0,0,
		     0,0,0,0,0   };
#define TEST_NO 34

int input_red[6]={ 11,30,38,57,58,63 };
#define RED_LED 6
#else                               //ESE

char inputstr[][10]={
  "EXT INT1","EXT INT2","BSC EN"  ,"CB RDY"  ," "       ,"SOL PS2" ,
  "NOT FLT" ,"LOAD"    ,"ANT"     ,"ION PS2" ," "       ,"BIAS 2"  ,
  "SPARE"   ,"SPARE"   ,"RAD ON"  ,"C/M DI"  ,"SPARE DI"," "       ,
  "GR PS2"  ," "       ,"BVR2 RDY","BVR AF"  ,"TWT DI"  ,"SIDE DI" ,
  "+25V PS" ,"+15V PS" ," "       ,"CAB AF"  ," "       ,"TWT2 AF" ,
  "PLS INH" ,"+5V PS"  ,"-15V PS" ,"SOL WF"  ,"SPARE"   ,"HV SW"   ,
  "REM RST" ,"RF LOAD" ,"HV INH"  ,"TWT2 WF" ,"MW WF"   ,"HV2 WF"  ,
  "NORMAL"  ,"BAT SHRT","LOC REST","HVPS AT" ,"HV1 WF"  ," "       ,
  "REMOTE"  ,"KA MODE" ,"STANDBY" ,"WT"      ,"TWT AT"  ,"INV AT"  ,
  "HV OFF"  ,"PLS ON"  ,"PLS OFF" ,"HV LOW"  ,"HV HI"   ,"WG PRES" ,
  "PWR ON"  ,"PWR OFF" ,"HV ON"   ,"CB FIRD" ," "       ,"ION I2"  };

char testm_str[27][10]={
  "+5V PS"  ,"-15V PS" ,"+25V PS" ,"+15V PS" ,                //4
  "HV1 WF"  ,"TWT2 WF" ,"MW WF"   ,"HV2 WF"  ,"SOL WF"  ,     //5
  "CAB AF"  ,"TWT2 AF" ,"BVR AF"  ,                           //3
  "TWT DI"  ,"SIDE DI" ,"C/M DI"  ,                           //3
  "WT"      ,"TWT AT"  ,"INV AT"  ,"HVPS AT" ,                //4
  "ION PS2" ,"BIAS 2"  , "SOL PS2","ION I2"  ,                //4
  "BVR2 RDY","CB RDY"  ,"WG PRES" ,"HV SW"  };                //4

int testm_strcnt[8]={ 0,4,9,12,15,19,23,27 };

int testmvb[27];
int testmvb_k[27]={  0,0,0,0,
		     0,0,0,0,0,
		     0,0,0,
		     0,0,0,
		     0,0,0,0,
		     0,0,0,0,
		     0,0,0,0    };
#define TEST_NO 27

int input_red[6]={ 11,30,38,57,58,63 };
#define RED_LED 6

#endif

int input_yellow[14]={ 7,8,14,36,37,43,44,48,54,55,56,60,61,62}; //A101 輸入黃燈的位置
int output_red[3]={ 4,14,15 };                                   //A101 輸出紅燈的位置
int output_yellow[6]={ 6,7,9,13,16,17 };                         //A101 輸出黃燈的位置

char outputstr[][10]={                              //輸出燈號名稱
  "SUB SYS" ,"FS SL EN",
  "DR INT"  ,"EXT INT" ,
  "ION I"   ,"COOLING" ,
  "RF LOAD" ,"ANT SW"  ,
  "KA LOAD" ,"RAD ON"  ,
  "NORMAL"  ,"STANDBY" ,
  "F/L EN"  ,"NOT RST" ,
  "CB FIRD" ,"FAULT"   ,
  "LOCAL"   ,"BAT SHRT",
  "PLS ON"  ,"PLS EN"  ,
  "HV RDY"  ,"HV ON"   ,
  "LVPS EN" ,"PWR ON"    };

FILE *fp16f,*fp24f,*fpdoc,*fpscal;                //16*16  24*24  檢修檔指標
LED led[48];                              //宣告led(37)
int ledv[48];                             //led亮滅狀態

int test_x,test_y,test_flag,err_flag;

char ledv_tbl[16]={ 47,14,16,15,17,18,19,47,    //rs232對應ledv值 (47:沒用)
		    47,21,22,23,24,25,47,20 };  //故障燈號

BUTTON but[BUT_NO];         //宣告but(23)
int butv[50];           //but按下或放開狀態

SEGMENT seg[50];        //宣告seg(21)
int segv[50];           //表頭值(rs232傳來的值)
int segv_buf[50];
int segve[50];          //異常旗標
int segv_scal[24];

/* (原始設定值)
int segv_scal[24]={ 5050,750,1000,1000,1000,          //A->D 放大值
		    3417,2461,2066,500,480,
		    263,276,280,273,293,
		    1000,1000,1000,1000,1000,
		    1000,1000,1000,1000      };
*/
int segv_offset[24]={    0,   0,   0,   0,   0,        //補償值
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0,   0,
			 0,   0,   0,   0      };

int segv_local[48]={    3900,4100,      //beam V        ;seg[0] 正常值範圍
			500,700,        //coll v        ;seg[1]
			140,180,        //peak1 beam I  ;seg[2]
			0,150,          //peak1 body I  ;seg[3]
			50,600,         //reg. V        ;seg[4]
			2600,3000,      //inverter V    ;seg[5]
			1000,1400,      //sol1 V        ;seg[6]
			250,340,        //vac-ion1 V    ;seg[7]
			20,150,         //inverter I    ;seg[8]
			220,280,        //sol1 I        ;seg[9]
			0,1000,         //vac-ion1 I    ;seg[10]
			47,60,          //+5V           ;seg[11]
			135,160,        //+15V          ;seg[12]
			140,160,        //-15V          ;seg[13]
			220,260,        //+25V          ;seg[14]
			140,180,        //peak1 beam I  ;seg[15]
			0,150,          //peak1 body I  ;seg[16]
			1000,1400,      //sol2 V        ;seg[17]
			220,280,        //sol2 I        ;seg[18]
			250,340,        //vac-ion2 V    ;seg[19]
			0,1000,         //vac-ion2 I    ;seg[20]
			300,600,        //timer         ;seg[21]
			300,600,        //no use
			300,600 };      //no use

BUTTON input[66];        //A101 輸入群組
int inputv[70];          //亮滅狀態旗標(取自rs232)
BUTTON output[24];       //A101 輸出群組
int outputv[24];         //亮滅狀態旗標(取自rs232)

char inputv_tbl[68]={   60,61,62,54,55,56,48,43,44,42,     //rs232 轉換對應表
			50,49,36,37, 2,26,18,19,20,12,
			13, 7, 8, 0, 1,63,64,65,59,51,
			52,53,45,46,47,39,40,41,33,34,
			35,27,28,29,21,22,23,15,16,17,
			 9, 3, 4, 5,66,66,38,30,57,58,
			10,11,25,32,31,24,14, 6        };  //66 沒用

char outputv_tbl[24]={  23,21,19,18, 5,22, 7, 1,16, 8,    //rs232 轉換對應表
			13,14,17, 4, 2,20,11, 0,12, 9,
			15, 6, 3,10                    };

BUTTON testm[TEST_NO];         //宣告自測燈號的資料結構
int testmv[TEST_NO];

int timer_cnt;
int com4_cnt;
int touch_cnt;
int test_cnt;
int push_cnt;

void interrupt new_proc_timerI( ... );        //中斷副程式
void interrupt new_proc_com4I( ... );         //觸控面板副程式(沒用)
void read_segscal();
void write_segscal();
void testprg_doc(int hander,int color);
void getdoc_offset();
void docread(int x,int y,int color,int dispi);
void chprint(int x,int y,unsigned char *buf,int width,int byte,int color);
void chstr16(int x,int y,unsigned char *str,int color);
void chstr24(int x,int y,unsigned char *str,int color);
void puttextxy(int x,int y,char *str,int color);
void puttextxy(int x,int y,char *str,int color,int offset);
void putledstr(LED led,int x,int y,char *str,int statue);
void show_num(int x,int y,float scal,int num,int fcolor,int bcolor,int solid);
void show_seg(SEGMENT &seg,int x,int y,int valu,int errflag);
void show_tim(SEGMENT &seg,int x,int y,int valu,int errflag);
void show_but(BUTTON &but,int x,int y,int statue);
void show_led(LED &led,int x,int y,int statue);
void show_color();
void init_led();
void disp_led(int statue);
void disp_but(int statue);
void disp_seg(int statue);
void disp_a101(int statue);
void disp_testm(int statue);
void disp_a109(int statue);
void init_but();
void init_seg();
void init_input();
void init_output();
void init_allv();
void init_testm();
void init_rs232();
void rx232();
void draw_hline(int x1,int y1,int x2,int y2);
void draw_vline(int x1,int y1,int x2,int y2);

void main()
{
  union REGS regs;
  void interrupt (*old_proc_timerI)( ... );
  void interrupt (*old_proc_com4I)( ... );
  int i,j,k,tmod,color;
  int x,y,offsetx,offsety;
  int elodata0,elodata1;
  char* str;
  union KB key;
  ELO elo;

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
if (TXMODE==0)                               //依照模式開啟檢修檔
  fpdoc=fopen("doc_atbm.txt","r");
else if (TXMODE==1)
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

  init_allv();                             //設定各項初始值

  old_proc_timerI=getvect(timerI);         //儲存舊有timerI中斷值
  old_proc_com4I=getvect(com4I);           //儲存舊有com4I中斷值

  disable();                           //disable任何輸出的中斷值
  setvect(timerI,new_proc_timerI);     //呼叫中斷副程式
  setvect(com4I,new_proc_com4I);       //呼叫觸控面板副程式
  outportb(0x021,0x00);                //interrupt enable reg
  enable();                            //enable任何輸出的中斷值

  svgainitg("c:\\tc\\bgi");           //觸控面板1024*768驅動程式
  outportb(0x2eb,0x80);               //dlab =1 address 3 bit 7
  outportb(0x2e8,0x0c);               //boudrate=9600   lsb
  outportb(0x2e9,0x00);               //                msb
  outportb(0x2eb,0x03);
  outportb(0x2ec,0x03);               //moden control reg
  outportb(0x2e9,0x00);               //interrupt enable reg
  init_rs232();                       //設定傳輸協定

main_loop:
  init_seg();                        //設定seg的各項屬性初始值
  init_but();                        //設定but的各項屬性初始值
  init_led();                        //設定led的各項屬性初始值
  init_input();                      //設定input的各項屬性初始值
  init_output();                     //設定output的各項屬性初始值

  status_cnt=0;                      //for display operation status
  status_temp=0;                     //status temp

//***************************************************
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

  disp_seg(1);                         //畫seg(表頭),but(按鈕),led(燈號)
  disp_but(1);
  disp_led(1);


  while(1)                             //無限迴圈
  {
    rx232();                              //呼叫rs232()
    key.i=0;
    while(bioskey(1))                     //偵測是否有按鍵按下
    {
      key.i=bioskey(0);                   //儲存值
    }
    elodata0=inportb(0x2ed);              //輸入觸控面板值(1個byte)
    if(elodata0 & 0x01)                   //若第一個位元為1,則表有效資料進入
    {
      for(i=0;i<9;i++) 	elo.a[i]=elo.a[i+1];  //
      touch_cnt=0;                            //begin to count
      push_cnt++;
      elo.a[9]=inportb(0x2e8);
      if((elo.a[0]==85)&&(elo.a[1]==84))    //check first 2 code right?
      {
	if((elo.a[2]==1)||(elo.a[2]==4))
	{
	  x=1024-((elo.b.x-600)*1024.0/3000.0);     // -> x coordinate
	  y=(elo.b.y-550)*768.0/2950.0;             // -> y coordinate
	  if(elo.a[2]==1)          //touch
	  {
	    sound(1500);
	    i=1 ;        //i=1 means disable
	  }
	  else           //elo.a[2]==4
	  {              //no touch
	    i=0;         //i=0 means enable
	    nosound();
	    if(outputv[21]==0)
	      butv[0]=1;                    //at HV on status
	  }

	  if(outputv[21]==1)            //HV off
	  {
	    if((x>but[0].locx) && (x<but[0].locx+but[0].hlen) &&
		(y>but[0].locy) && (y<but[0].locy+but[0].vlen))
	    {
	      butv[0]=i;
	      if(i)  sound(1500);   //disable; beep to warning
	      if(i==0)  goto test_self;   //enable goto self_test
	    }
	  }
	  if((x>but[1].locx) && (x<but[1].locx+but[1].hlen) &&
	      (y>but[1].locy) && (y<but[1].locy+but[1].vlen))
	  {
	    butv[1]=i;
	    if(i)  sound(1500);
	    if(i==0)  goto view_a101;
	  }

	  if((x>but[14].locx) && (x<but[14].locx+but[14].hlen) &&   //meter adj
	      (y>but[14].locy) && (y<but[14].locy+but[14].vlen))
	  {
	    butv[14]=1;
	    seg_no=0;
	  }
	  if((x>but[15].locx) && (x<but[15].locx+but[15].hlen) &&    //data base
	      (y>but[15].locy) && (y<but[15].locy+but[15].vlen))
	  {
	    if(i)  sound(1500);
	    butv[15]=i^1;
	    goto data_base;
	  }

	  if((x>but[10].locx) && (x<but[10].locx+but[10].hlen) &&
	      (y>but[10].locy) && (y<but[10].locy+but[10].vlen))
	  {
	    if(i)  sound(1500);
	    butv[10]=i;     //windows arc test
	  }
	  if((x>but[11].locx) && (x<but[11].locx+but[11].hlen) &&
	      (y>but[11].locy) && (y<but[11].locy+but[11].vlen))
	  {
	    if(i)  sound(1500);
	    butv[11]=i;    //twt arc test
	  }
	  if((x>but[12].locx) && (x<but[12].locx+but[12].hlen) &&
	      (y>but[12].locy) && (y<but[12].locy+but[12].vlen))
	  {
	    if(i)  sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x9e);       // fault reset
	    butv[12]=i;
	  }

	  if((x>but[2].locx) && (x<but[2].locx+but[2].hlen) &&
	      (y>but[2].locy) && (y<but[2].locy+but[2].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x38);
	    butv[2]=i;
	  }
	  if((x>but[3].locx) && (x<but[3].locx+but[3].hlen) &&
	      (y>but[3].locy) && (y<but[3].locy+but[3].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x49);
	    butv[3]=i;
	  }
	  if((x>but[4].locx) && (x<but[4].locx+but[4].hlen) &&
	      (y>but[4].locy) && (y<but[4].locy+but[4].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x5a);
	    butv[4]=i;
	  }
	  if((x>but[5].locx) && (x<but[5].locx+but[5].hlen) &&
	      (y>but[5].locy) && (y<but[5].locy+but[5].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x6b);
	    butv[5]=i;
	  }
	  if((x>but[6].locx) && (x<but[6].locx+but[6].hlen) &&
	      (y>but[6].locy) && (y<but[6].locy+but[6].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x7c);
	    butv[6]=i;
	  }
	  if((x>but[7].locx) && (x<but[7].locx+but[7].hlen) &&
	      (y>but[7].locy) && (y<but[7].locy+but[7].vlen))
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x8d);
	    butv[7]=i;
	  }
// press down mode-buttom till 3 time PRESS_CNT_VALUE
	  if((x>but[8].locx) && (x<but[8].locx+but[8].hlen) &&
	      (y>but[8].locy) && (y<but[8].locy+but[8].vlen))
	   {
	    if(i)
	      sound(1500);
	    else
	    if(push_cnt>PRESS_CNT_VALUE*4)
	      goto a109;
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
		butv[14]=0;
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
		butv[14]=0;
		goto main_loop;
	      }
	    }
      }
/////////////////////////////////////////////////////////////////////////
//5:30 quickly set
	  if((x>seg[21].locx) && (x<seg[21].locx+60) &&
	    (y>seg[21].locy) && (y<seg[21].locy+40) )  //pressed seg[21]
	  {
	    if(i)
	      sound(1500);
	    else
	      if(push_cnt>PRESS_CNT_VALUE)
		outportb(0x3f8,0x8e);
	  }

if(butv[14]==1)         //meter adj
{
  for(i=0;i<21;i++)
  {
  if((x>seg[i].locx) && (x<seg[i].locx+13*seg[i].byte*seg[i].scal) &&
	    (y>seg[i].locy) && (y<seg[i].locy+7*seg[i].byte*seg[i].scal) )
    {
      seg_no=i;
      first_p=1;
      break;
    }
  }
}

	}     //if((elo.a[2]==1)||(elo.a[2]==4))
      }       //if((elo.a[0]==85)||(elo.a[1]==84))
    }         //if(elodata0 & 0x01)
  else            //no data in
    {
      if(touch_cnt>2)        //2 (how long?)  prevent the key locked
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

    if(outputv[21]==0)      butv[0]=1;

    disp_seg(0);
    disp_but(0);
    disp_led(0);

    if(key.ch[0])
    {
      switch(key.ch[0])
      {
	case ESC:
	  goto quit;
	case F1:
	  goto test_self;
	case F2:
	  goto view_a101;
	case F4:
	  butv[14]=1;
	case F5:
	  first_pp=1;
	  goto a109;
	case F6:
	  goto data_base;
      }
    }
    else
    {
      switch (key.ch[1])
      {
	case INS:
	  break;
	case F1:
	  goto view_a101;
	case F2:
	  goto test_self;
	case F4:
	  butv[14]=1;
	case F5:
	  first_pp=1;
	  goto a109;
	case F6:
	  goto data_base;
      }
    }
  }

view_a101:
  setfillstyle(SOLID_FILL,0);
  gbar(0,0,1023,767);        //draw background
  settextstyle(1,0,1);
  puttextxy(330,680,"INPUT GROUP",15);        //white color text
  puttextxy(819,680,"OUTPUT GROUP",15);
  settextstyle(0,0,1);
  setcolor(15);              //black color
  setlinestyle(0,0,1);      //solid line
  moveto(25,675);
  linerel(0,15);
  linerel(290,0);
  moveto(750,675);
  linerel(0,15);
  linerel(-288,0);
  moveto(777,675);
  linerel(0,15);
  linerel(35,0);
  moveto(1000,675);
  linerel(0,15);
  linerel(-35,0);

  setcolor(0);
  rectangle(24,714,136,756);
  rectangle(321,714,433,756);
  rectangle(619,714,731,756);
  setfillstyle(SOLID_FILL,0x2E);
  gbar(25,715,135,755);                 //draw the 3 indicated lamps
  outtextxy(36,732,"NORMALLY ON");
  setfillstyle(SOLID_FILL,0x28);
  gbar(322,715,432,755);
  outtextxy(330,732,"NORMALLY OFF");
  setfillstyle(SOLID_FILL,0x44);
  gbar(620,715,730,755);
  outtextxy(640,732,"OPERATION");

  disp_a101(1);
//draw status box
     settextstyle(1,0,1);
     setcolor(0x1e);                //near white
     outtextxy(28,20,"STATUS :");
     outtextxy(28,21,"STATUS :");
     setfillstyle(SOLID_FILL,8);    //deep gray
     gbar(110,15,250,50);
     setcolor(0x2b);               //orange
     rectangle(110,15,250,50);

  while(1)
  {
   if(outputv[23]==0)   status_cnt=1;         //power on
   if(outputv[20]==0)   status_cnt=2;         //hv rdy
   if(outputv[21]==0)   status_cnt=3;         //hv on
   if(outputv[19]==0)   status_cnt=4;         //pls en
   if(outputv[18]==0)   status_cnt=5;         //pls on

   if(status_cnt!=status_temp)
   {
     status_temp=status_cnt;
     setfillstyle(SOLID_FILL,8);    //deep gray
     gbar(111,16,249,49);
     settextstyle(1,0,1);
     setcolor(0x2b);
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
     }
     settextstyle(0,0,1);
   }

    rx232();
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    elodata0=inportb(0x2ed);
    if(elodata0 & 0x01)
    {
      for(i=0;i<9;i++)
	elo.a[i]=elo.a[i+1];
      elo.a[9]=inportb(0x2e8);
      if((elo.a[0]==85)&&(elo.a[1]==84))
      {
	if((elo.a[2]==1)||(elo.a[2]==4))
	{
	  x=1024-((elo.b.x-600)*1024.0/3000.0);
	  y=(elo.b.y-550)*768.0/2950.0;
	  if(elo.a[2]==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
	  if((x>but[13].locx) && (x<but[13].locx+but[13].hlen) &&
	       (y>but[13].locy) && (y<but[13].locy+but[13].vlen))
	  {
	    if(tmod)
	      sound(1500);
	    butv[13]=tmod;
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
	  goto main_loop;
      }
    }
    disp_a101(0);
  }

test_self:
  init_testm();
  test_flag=1;
  err_flag=0;
  setfillstyle(SOLID_FILL,7);
  gbar(0,0,1023,579);
  setfillstyle(SOLID_FILL,0);
  gbar(0,580,1023,767);
  setlinestyle(0,0,3);
  setcolor(15);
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
    elodata0=inportb(0x2ed);
    if(elodata0 & 0x01)
    {
      for(i=0;i<9;i++)
	elo.a[i]=elo.a[i+1];
      elo.a[9]=inportb(0x2e8);
      if((elo.a[0]==85)&&(elo.a[1]==84))
      {
	if((elo.a[2]==1)||(elo.a[2]==4))
	{
	  x=1024-((elo.b.x-600)*1024.0/3000.0);
	  y=(elo.b.y-550)*768.0/2950.0;
	  if(elo.a[2]==1)
	  {
	    tmod=1 ;
	  }
	  else
	  {
	    tmod=0;
	    nosound();
	  }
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
	  goto main_loop;
      }
    }
    if(test_flag)
    {
      if(test_cnt==3)
      {
	test_cnt++;
	testm[test_x].color0=0x74 ;//0x5c;
	testm[test_x].color1=0x74 ;//0x0e;
	testm[test_x].color2=0x74 ;//0x74;
	testmv[test_x]=testmv[test_x]^1;
      }
      if(test_cnt==16)
      {
	test_cnt++;
	err_flag=0;
	if(testmvb[test_x] != testmvb_k[test_x])
	  err_flag=1;
	if(err_flag)
	{
	  testm[test_x].color0=0x28 ;//0x5c;
	  testm[test_x].color1=0x28 ;//0x0e;
	  testm[test_x].color2=0x28 ;//0x74;
	  testmv[test_x]=testmv[test_x]^1;
	  test_flag=0;

	  testprg_doc(test_x,0x0c);
	  chstr24(400,30,teststr[1],7);
	  chstr24(400,30,teststr[3],0x28);
	}
	else
	{
	  testm[test_x].color0=0x2e ;//0x5c;
	  testm[test_x].color1=0x2e ;//0x0e;
	  testm[test_x].color2=0x2e ;//0x74;
	  testmv[test_x]=testmv[test_x]^1;
	}

	if(testm_strcnt[test_y+1]-1==test_x)
	{
	  if(err_flag==0)
	    butv[test_y+16]=0;
	  test_y++;
	}
      }
      if(test_cnt>20)
      {
	test_cnt=0;
	test_x++;
	if(test_x>=TEST_NO)
	{
	  test_flag=0;
	  test_x=0;
	  test_y=0;
	  chstr24(400,30,teststr[1],7);
	  chstr24(400,30,teststr[2],0x2e);
	}
      }
    }
    disp_testm(0);
  }

data_base:
  setfillstyle(SOLID_FILL,0);
  gbar(1,1,1023,767);
  show_but(but[44],900,710,butv[44]);
  for(i=45;i<50;i++)
     show_but(but[i],10,50+(i-45)*150,butv[i]);
  for(i=50;i<60;i++)
     show_but(but[i],150,50+(i-50)*70,butv[i]);

  while(1)
  {
    rx232();
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    elodata0=inportb(0x2ed);
    if(elodata0 & 0x01)
    {
      for(i=0;i<9;i++)
	elo.a[i]=elo.a[i+1];
      elo.a[9]=inportb(0x2e8);
      if((elo.a[0]==85)&&(elo.a[1]==84))
      {
	if((elo.a[2]==1)||(elo.a[2]==4))
	{
	  x=1024-((elo.b.x-600)*1024.0/3000.0);
	  y=(elo.b.y-550)*768.0/2950.0;
	  if(elo.a[2]==1)
	    i=1 ;
	  else
	    i=0;
	  }

	if((x>but[45].locx) && (x<but[45].locx+but[45].hlen) &&
	   (y>but[45].locy) && (y<but[45].locy+but[45].vlen))
	  {
	    for(k=45;k<50;k++) butv[k]=0;
	    butv[45]=1;base_title=1;p_flag=1;
	    for(k=0;k<10;k++)
	      strcpy(data_base[k],base_hvps[k]);
	  }
	if((x>but[46].locx) && (x<but[46].locx+but[46].hlen) &&
	   (y>but[46].locy) && (y<but[46].locy+but[46].vlen))
	  {
	    for(k=45;k<50;k++) butv[k]=0;
	    butv[46]=1;base_title=2;p_flag=1;
	    for(k=0;k<10;k++)
	      strcpy(data_base[k],base_clm[k]);
	  }
	if((x>but[47].locx) && (x<but[47].locx+but[47].hlen) &&
	   (y>but[47].locy) && (y<but[47].locy+but[47].vlen))
	  {
	    for(k=45;k<50;k++) butv[k]=0;
	    butv[47]=1;base_title=3;p_flag=1;
	    for(k=0;k<10;k++)
	      strcpy(data_base[k],base_fpa[k]);
	  }
	if((x>but[48].locx) && (x<but[48].locx+but[48].hlen) &&
	   (y>but[48].locy) && (y<but[48].locy+but[48].vlen))
	  {
	    for(k=45;k<50;k++) butv[k]=0;
	    butv[48]=1;base_title=4;p_flag=1;
	    for(k=0;k<10;k++)
	      strcpy(data_base[k],base_sys[k]);
	  }
	if((x>but[49].locx) && (x<but[49].locx+but[49].hlen) &&
	   (y>but[49].locy) && (y<but[49].locy+but[49].vlen))
	  {
	   for(k=45;k<50;k++) butv[k]=0;
	    butv[49]=1;base_title=5;p_flag=1;
	   for(k=0;k<1;k++)
	    strcpy(data_base[k],base_else[k]);
	  }
  if(p_flag)
   {
    setfillstyle(SOLID_FILL,0);
    gbar(200,1,500,767);
    for(k=0;k<10;k++)
    chstr16(200,50+k*70,data_base[k],15);
    p_flag=0;
  }

	if((x>but[44].locx) && (x<but[44].locx+but[44].hlen) &&
	   (y>but[44].locy) && (y<but[44].locy+but[44].vlen))
	  {
	    if(i)
	     sound(1500);
	    butv[44]=i;
	    if(i==0)
	       goto main_loop;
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
	  goto main_loop;
      }
    }
}

a109:
  setfillstyle(SOLID_FILL,0);
  gbar(1,1,1023,767);
  setlinestyle(0,0,3);
  setcolor(15);
  rectangle(1,1,1022,766);
  for(k=0;k<18;k++)
    a109_v[k]=segv[30+k];
  disp_a109(1);
  while(1)
  {
    rx232();
    key.i=0;
    while(bioskey(1))
    {
      key.i=bioskey(0);
    }
    elodata0=inportb(0x2ed);
    if(elodata0 & 0x01)
    {
      for(i=0;i<9;i++)
	elo.a[i]=elo.a[i+1];
      elo.a[9]=inportb(0x2e8);
      if((elo.a[0]==85)&&(elo.a[1]==84))
      {
	if((elo.a[2]==1)||(elo.a[2]==4))
	{
	  x=1024-((elo.b.x-600)*1024.0/3000.0);
	  y=(elo.b.y-550)*768.0/2950.0;
	  if(elo.a[2]==1)
	    i=1 ;
	  else
	    i=0;
  for(j=30;j<48;j++)
  {
  if((x>seg[j].locx) && (x<seg[j].locx+80) && (y>seg[j].locy) &&
  (y<seg[j].locy+38) )
    {
      segve[seg_no1+30]=0;
      seg_no1=j-30;
      first_pp=1;
      segve[j]=1;
      break;
    }
  }
if(first_pp==1)
    {
     for(j=0;j<4;j++)
	    if((x>but[j+33].locx) && (x<but[j+33].locx+but[j+33].hlen) &&
		(y>but[j+33].locy) && (y<but[j+33].locy+but[j+33].vlen))
	    {
	      butv[j+33]=i;
	      if(i)          sound(1500);
	      if(i==0) a109_v[seg_no1]= a109_v[seg_no1]+pow(10,(3-j));
	    }
      for(j=0;j<4;j++)
	    if((x>but[j+37].locx) && (x<but[j+37].locx+but[j+37].hlen) &&
		(y>but[j+37].locy) && (y<but[j+37].locy+but[j+37].vlen))
	    {
	      butv[j+37]=i;
	      if(i)          sound(1500);
	      if(i==0) a109_v[seg_no1]= a109_v[seg_no1]-pow(10,(3-j));
	    }
    }

	  if((x>but[41].locx) && (x<but[41].locx+but[41].hlen) &&
	       (y>but[41].locy) && (y<but[41].locy+but[41].vlen))
	  {
	    if(i)
	     sound(1500);
	    butv[41]=i;
	    first_pp=0;
	    segve[seg_no1+30]=0;
	    seg_no1=0;seg_no1_old=-1;
	    if(i==0)
	       goto main_loop;
	   }
	  if((x>but[42].locx) && (x<but[42].locx+but[42].hlen) &&
	       (y>but[42].locy) && (y<but[42].locy+but[42].vlen))
	  {
	    if(i)
	     sound(1500);
	    butv[42]=i;
	    first_pp=0;
	    segve[seg_no1+30]=0;
	    seg_no1=0;seg_no1_old=-1;
	    if(i==0)
	       goto main_loop;
	  }
	}
      }
    }
    disp_a109(0);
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
	  goto main_loop;
      }
    }
}

quit:
  show_color();
  getch();
  closegraph();
  fclose(fp24f);
  fclose(fp16f);
  fclose(fpdoc);
  disable();
  setvect(timerI,old_proc_timerI);
  setvect(com4I,old_proc_com4I);
  enable();

}

void interrupt new_proc_timerI( ... )
{
  timer_cnt++;
  touch_cnt++;
  test_cnt++;
}

void interrupt new_proc_com4I( ... )
{
  segv[21]++;
  com4_cnt++;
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
  int xbuf,ybuf,intv,enufv,fcolor,bcolor,pobuf,i;
  int offsetx,offsety;          //基本長寬+補償長度+補償寬度
  int marx=4,mary=3,midx=3;     //數字與邊框的x、y距離和數字間的間距
  int flag=0;                   //判定是否為-15V表頭
  if((x==900) && (y==148))      // flag=1 為-15V表頭
    flag=1;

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

    if(errflag)
      setfillstyle(SOLID_FILL,seg.ebcolor);
    else
      setfillstyle(SOLID_FILL,seg.bcolor);
    gbar(x+2,y+2,x-2+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	 pobuf+offsetx*seg.byte*2,
	 y-2+int((8*2+mary*2)*seg.scal)+offsety*4);

    setcolor(15);
    setlinestyle(0,0,1);
    rectangle(x,y,x+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	      pobuf+offsetx*seg.byte*2,
	      y+int((8*2+mary*2)*seg.scal)+offsety*4);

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
  xbuf=x+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
       pobuf+offsetx*seg.byte*2;
  xbuf=xbuf-(marx+8)*seg.scal-offsetx*2;
  ybuf=y+mary*seg.scal;
  for(i=0;i<seg.byte;i++)
  {
    enufv=intv%10;
    intv=intv/10;
    if(flag==1)
    {

      if(i==3 && valu> 50)
	enufv=11;
    }

    if(seg.locx!=PARAMETER_X || seg.locy!=PARAMETER_Y)
    {
      if(enufv==0)
      {
	if(i==3)
	  enufv=10;
      }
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



void show_tim(SEGMENT &seg,int x,int y,int valu,int errflag)
{
  int xbuf,ybuf,intv,enufv,fcolor,bcolor,pobuf,i;
  int offsetx,offsety;
  int marx=4,mary=3,midx=3;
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

    if(errflag)
      setfillstyle(SOLID_FILL,seg.ebcolor);
    else
      setfillstyle(SOLID_FILL,seg.bcolor);
    gbar(x+2,y+2,x-2+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	 pobuf+offsetx*seg.byte*2,
	 y-2+int((8*2+mary*2)*seg.scal)+offsety*4);

    setcolor(15);
    setlinestyle(0,0,1);
    rectangle(x,y,x+int((8*seg.byte+2*marx+midx*(seg.byte-1))*seg.scal)+
	      pobuf+offsetx*seg.byte*2,
	      y+int((8*2+mary*2)*seg.scal)+offsety*4);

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
      if(i==3)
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
    floodfill(x+but.hlen/2+but.offsetx,y+but.vlen-but.offsety/2,but.lcolor);

    if(but.str_cnt)
    {
      if(but.statue)
	color=15;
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
//	  setfillstyle(SOLID_FILL,but.color2);
//	  floodfill(x+(but.hlen-len*8)/2,y+but.vlen/2-4,but.lcolor);
	  setcolor(0);
	  len=strlen(but.str0);
	  outtextxy(x+(but.hlen-len*11)/2,y+but.vlen/2-12,but.str0);
	}
	else
	{
//	  setfillstyle(SOLID_FILL,but.color1);
//	  floodfill(x+(but.hlen-len*8)/2,y+but.vlen/2-4,but.lcolor);
	  setcolor(0);
	  len=strlen(but.str1);
	  outtextxy(x+(but.hlen-len*11)/2,y+but.vlen/2-12,but.str1);

	}
	settextstyle(0,0,1);

      }
      else if(but.str_cnt==4)
      {
	len=strlen(but.str0);
	chstr16(x+(but.hlen-len*8)/2,y+but.vlen/2-8,but.str0,color);
      }
      else if(but.str_cnt==5)
      {
	len=strlen(but.str0);
	chstr24(x+(but.hlen-len*12)/2,y+but.vlen/2-12,but.str0,color);
      }
    }
  }
}

void putledstr(LED led,int x,int y,char *str,int statue)
{
  int len;
  int color=15;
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
/*    led[i].statue=-1;  */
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
    led[i].color_off=0x1e;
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
//  show_led(led[0],x+0*offsetx,y,ledv[0]);
  if(outputv[22]!=0)
    for(i=0;i<48;i++)
      ledv[i]=0;
  show_led(led[0],x+0*offsetx,y,ledv[0]);
  show_led(led[1],x+1*offsetx,y,ledv[1]);
  show_led(led[2],x+2*offsetx,y,ledv[2]);
  show_led(led[3],x+3*offsetx,y,ledv[3]);
  show_led(led[4],x+4*offsetx,y,ledv[4]);
  if(statue)
  {
    for(i=0;i<5;i++)
      putledstr(led[i],x+i*offsetx,y,ledstr[i*2],1);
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
  if(TXMODE==1)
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

  show_led(led[19],480,y,ledv[19]);
  if(statue)
    putledstr(led[19],480,y,ledstr[19*2],0);

  x=610;
//  y=695;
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



  if(TXMODE==1)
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
    puttextxy(150,750,"CROWBAR FAULTS",15);
    puttextxy(417,750,"HV INHIBIT FAULTS",15);
    puttextxy(716,750,"PULSE INHIBIT FAULTS",15);
    if(TXMODE==1)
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
  int x,y,i;
  y=40;

  show_but(but[15],905,180,butv[45]);
  show_but(but[14],905,240,butv[14]);
  show_but(but[0],905,300,butv[0]);
  show_but(but[1],905,360,butv[1]);

  show_but(but[8],390,405+y,butv[8]);
  show_but(but[9],520,405+y,butv[9]);

  show_but(but[10],390,480+y,butv[10]);
  show_but(but[11],520,480+y,butv[11]);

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
    settextstyle(1,0,1);
    puttextxy(422,421,"MODE",0);
    puttextxy(511,421,"BATTLE SHORT",0);
    puttextxy(422,421-2,"MODE",0x1f);
    puttextxy(511,421-2,"BATTLE SHORT",0x1f);
    settextstyle(0,0,1);
  }
}

void disp_seg(int statue)       //1:draw for changing or first draw
{
  static segi=0;                //preserves variable value
  int text_color=15;
  int y=10,z=15,i,j,x;

  if(statue)
  {
    show_seg(seg[0],10,10,segv[0],segve[0]);
    show_seg(seg[1],265,10,segv[1],segve[1]);

    show_seg(seg[5],520,10,segv[5],segve[5]);
    show_seg(seg[8],710,10,segv[8],segve[8]);

    show_seg(seg[11],940,10,segv[11],segve[11]);      //+5V
    show_seg(seg[12],940,32+y,segv[12],segve[12]);     //+15V
    show_seg(seg[13],940,54+2*y,segv[13],segve[13]);    //-15V
    show_seg(seg[14],940,76+3*y,segv[14],segve[14]);    //+25V
    show_seg(seg[4],333,260+2*z,segv[4],segve[4]);

    if(TXMODE==1)              //two ways
    {
      show_seg(seg[6],550,115+z,segv[6],segve[6]);
      show_seg(seg[7],550,245+2*z,segv[7],segve[7]);
      show_seg(seg[9],740,115+z,segv[9],segve[9]);
      show_seg(seg[10],740,245+2*z,segv[10],segve[10]);
      show_seg(seg[2],25,245+2*z,segv[2],segve[2]);
      show_seg(seg[3],180,245+2*z,segv[3],segve[3]);

      show_seg(seg[17],550,163+z,segv[17],segve[17]);
      show_seg(seg[19],550,293+2*z,segv[19],segve[19]);
      show_seg(seg[18],740,163+z,segv[18],segve[18]);
      show_seg(seg[20],740,293+2*z,segv[20],segve[20]);
      show_seg(seg[15],25,293+2*z,segv[15],segve[15]);
      show_seg(seg[16],180,293+2*z,segv[16],segve[16]);
    }
    else           //TXMODE!=1
    {
      i=20;
      show_seg(seg[6],550-12,i+115+z,segv[6],segve[6]);
      show_seg(seg[7],550-12,i+245+2*z,segv[7],segve[7]);
      show_seg(seg[9],740-12,i+115+z,segv[9],segve[9]);
      show_seg(seg[10],740-12,i+245+2*z,segv[10],segve[10]);
      show_seg(seg[2],25-12,i+245+2*z,segv[2],segve[2]);
      show_seg(seg[3],180-12,i+245+2*z,segv[3],segve[3]);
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
      if(CHINESE==1)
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
    segv[7]=312;
    segv[10]=51;
    segv[11]=50;
    segv[12]=150;
    segv[13]=150;
    segv[14]=250;
    segve[7]=0;
    segve[10]=0;
    segve[11]=0;
    segve[12]=0;
    segve[13]=0;
    segve[14]=0;
    segi++;
    if(segi>=22)         //every mete scan one time
      segi=0;
    if(segi==21)
    {
      i=segv[21]/60;
      i=i*100+segv[21]%60;
      show_tim(seg[21],seg[21].locx,seg[21].locy,i,segve[21]);
    }
    if(segi<15)
      show_seg(seg[segi],seg[segi].locx,seg[segi].locy,segv[segi],segve[segi]);
    if(segi>=15 && segi<21)
    {
      if(TXMODE==1)
	show_seg(seg[segi],seg[segi].locx,seg[segi].locy,segv[segi],segve[segi]);
    }
  }
  if(statue)          //statue=1
  {
   if(CHINESE==1)
     {
      chstr24(85,115,"集束電壓",text_color);
      chstr24(340,115,"集極電壓",text_color);
      chstr24(356,340+2*z,"調節器電壓",text_color);
      chstr24(530,90,"轉換電源電壓",text_color);
      chstr24(720,90,"轉換電源電流",text_color);
     }
   else
   {
    settextstyle(0,0,2);
    puttextxy(90+3,120+3,"BEAM",text_color,2);
    puttextxy(70+3,140+3,"VOLTAGE",text_color,2);

    puttextxy(345+3,120+3,"COLL",text_color,2);
    puttextxy(325+3,140+3,"VOLTAGE",text_color,2);

    puttextxy(400,335+2*z,"REG",text_color);
    puttextxy(370,355+2*z,"VOLTAGE",text_color);

    settextstyle(1,0,1);
    puttextxy(533,80,"HVPS INVERTER",text_color);
    puttextxy(563,97,"VOLTAGE",text_color);

    puttextxy(723,80,"HVPS INVERTER",text_color);
    puttextxy(752,97,"CURRENT",text_color);
   }
    settextstyle(0,0,2);
    puttextxy(240+3,40+3,"K",text_color,2);
    puttextxy(240+3,60+3,"V",text_color,2);
    puttextxy(495+3,40+3,"K",text_color,2);
    puttextxy(495+3,60+3,"V",text_color,2);
    puttextxy(502,290+2*z,"KV",text_color);
    settextstyle(1,0,1);
    puttextxy(688,35,"V",text_color);
    puttextxy(870,35,"A",text_color);

    puttextxy(900,15,"+5V",text_color);
    puttextxy(890,37+y,"+15V",text_color);
    puttextxy(890,59+2*y,"-15V",text_color);
    puttextxy(890,81+3*y,"+25V",text_color);
   if(CHINESE)
      chstr16(946,105+4*y,"直流電源",text_color);
    else
      puttextxy(950,100+4*y,"DC P.S.",text_color);

  if(TXMODE==1)
    {
      x=0;  y=0;
    }
  else
    {
      x=13;   y=-10;
    }

  if(CHINESE==1)
     {
      chstr24(565,215+z+y,"螺管電壓",text_color);
      chstr24(755,215+z+y,"螺管電流",text_color);
      chstr24(535,345+2*z+y,"真空離子電壓",text_color);
      chstr24(725,345+2*z+y,"真空離子電流",text_color);
      chstr24(13,345+2*z+y,"峰值集束電流",text_color);
      chstr24(177,345+2*z+y,"峰值體電流",text_color);
     }
  else
     {
      puttextxy(567,210+z+y,"SOLENOID",text_color);
      puttextxy(570,227+z+y,"VOLTAGE",text_color);

      puttextxy(757,210+z+y,"SOLENOID",text_color);
      puttextxy(760,227+z+y,"CURRENT",text_color);

      puttextxy(570,340+2*z+y,"VAC-ION",text_color);
      puttextxy(570,355+2*z+y,"VOLTAGE",text_color);

      puttextxy(762,340+2*z+y,"VAC-ION",text_color);
      puttextxy(760,355+2*z+y,"CURRENT",text_color);

      puttextxy(31,340+2*z+y,"PEAK BEAM",text_color);
      puttextxy(41,355+2*z+y,"CURRENT",text_color);

      puttextxy(185,340+2*z+y,"PEAK BODY",text_color);
      puttextxy(198,355+2*z+y,"CURRENT",text_color);
     }
      puttextxy(667+x,150+z,"V",text_color);
      puttextxy(857+x,150+z,"A",text_color);
      puttextxy(667+x,280+2*z,"KV",text_color);
      puttextxy(857+x,280+2*z,"uA",text_color);
      puttextxy(140+x,280+2*z,"A",text_color);
      puttextxy(297+x,280+2*z,"A",text_color);

    settextstyle(0,0,1);
    if(TXMODE==1)
    {
      puttextxy(13,268+2*z,"1",text_color);
      puttextxy(13,313+2*z,"2",text_color);
      puttextxy(168,268+2*z,"1",text_color);
      puttextxy(168,313+2*z,"2",text_color);
      puttextxy(538,155,"1",text_color);
      puttextxy(538,200,"2",text_color);
      puttextxy(538,297,"1",text_color);
      puttextxy(538,342,"2",text_color);

      puttextxy(728,155,"1",text_color);
      puttextxy(728,200,"2",text_color);
      puttextxy(728,297,"1",text_color);
      puttextxy(728,342,"2",text_color);
    }
  if(CHINESE==1)
    chstr16(415,540+40,"暖機計時",text_color);
  else
    puttextxy(395,540+50,"STANDBY TIMER",15);
  }
}

void disp_a101(int statue)
{
    int x,y,offsetx,offsety,i,j;
    if(statue)
    {
    }
    x=25;
    y=20;
    offsetx=125;
    offsety=55;
    for(j=0;j<11;j++)
    {
      for(i=0;i<6;i++)
      {
	show_but(input[j*6+i],x+i*offsetx,y+j*offsety+offsety,
	inputv[j*6+i]);
      }
    }
    for(j=0;j<12;j++)
      for(i=6;i<8;i++)
    {
      {
	show_but(output[j*2+i-6],x+i*offsetx,y+j*offsety,
	outputv[j*2+i-6]);
      }
    }
    show_but(but[13],830,710,butv[13]);
}

void init_but()
{
  int i;
  for(i=0;i<BUT_NO;i++)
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
  strcpy(but[45].str0,"高壓電原");
  strcpy(but[46].str0,"邏輯監控");
  strcpy(but[47].str0,"後級放大");
  strcpy(but[48].str0,"系統環控");
  strcpy(but[49].str0,"其    它");
  for(i=45;i<50;i++)     //buttoms of data_base title
    but[i].str_cnt=4;
  for(i=50;i<60;i++)     //buttoms of data_base item
   {
     but[i].hlen=60;
     but[i].vlen=40;
     but[i].color0=0x0f;
     but[i].color1=0x4f;
     but[i].color2=0x7f;
     but[i].str_cnt=1;
     but[i].offsetx=7;
     but[i].offsety=7;
     itoa((i-49),but[i].str0,10);
     butv[i]=0;
   }
  
for(i=24;i<44;i++)     //buttoms of add-sub key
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
  for(i=33;i<43;i++)
   {
     but[i].color0=0x54;        //purple
     but[i].color1=0x3c;
     but[i].color2=0x84;
   }
  but[32].hlen=100;but[43].hlen=100;
  but[41].hlen=100;but[42].hlen=100;
  strcpy(but[24].str0,"+1000");
  strcpy(but[25].str0,"+100");
  strcpy(but[26].str0,"+10");
  strcpy(but[27].str0,"+1");
  strcpy(but[28].str0,"-1000");
  strcpy(but[29].str0,"-100");
  strcpy(but[30].str0,"-10");
  strcpy(but[31].str0,"-1");

  strcpy(but[33].str0,"+10");
  strcpy(but[34].str0,"+1");
  strcpy(but[35].str0,"+.1");
  strcpy(but[36].str0,"+.01");
  strcpy(but[37].str0,"-10");
  strcpy(but[38].str0,"-1");
  strcpy(but[39].str0,"-.1");
  strcpy(but[40].str0,"-.01");

if (CHINESE)
 {
  but[0].str_cnt=4;               //16*16 中文字
  strcpy(but[0].str0,"自   測");
  but[1].str_cnt=4;               //16*16 中文字
  strcpy(but[1].str0,"顯示 A101");
  but[14].str_cnt=4;               //16*16 中文字
  strcpy(but[14].str0,"表頭調校");
  but[15].str_cnt=4;               //16*16 中文字
  strcpy(but[15].str0,"準位調校");
  but[32].str_cnt=4;
  strcpy(but[32].str0,"離開+儲存");
  but[43].str_cnt=4;
  strcpy(but[43].str0,"離開+不存");
  but[41].str_cnt=4;
  strcpy(but[41].str0,"離開+儲存");
  but[42].str_cnt=4;
  strcpy(but[42].str0,"離開+不存");
 }
else
 {
  but[0].str_cnt=1;               //1 string
  strcpy(but[0].str0,"SELF TEST");
  but[1].str_cnt=1;
  strcpy(but[1].str0,"DISP A101");
  but[14].str_cnt=1;
  strcpy(but[14].str0,"METER CAL.");
  but[15].str_cnt=1;
  strcpy(but[15].str0,"DATA BASE");

  //but[15].str_cnt=2;                   //2 strings
  //strcpy(but[15].str0,"THRESHOLD");
  //strcpy(but[15].str1,"VALUE ADJ");
  but[32].str_cnt=1;
  strcpy(but[32].str0,"EXIT+SAVE");
  but[43].str_cnt=1;
  strcpy(but[43].str0,"EXIT+ABORT");
  but[41].str_cnt=1;
  strcpy(but[41].str0,"EXIT+SAVE");
  but[42].str_cnt=1;
  strcpy(but[42].str0,"EXIT+ABORT");
  but[44].str_cnt=1;
  strcpy(but[44].str0,"RETURN");
}

  but[13].color0=0x0f;             //light
  but[13].color1=0x4f;             //little blue
  but[13].color2=0x7f;             //deep blue
  but[13].str_cnt=1;               //1 line string
  but[13].vlen=50;
  strcpy(but[13].str0,"RETURN");

  but[8].hlen=110;
  but[8].vlen=50;
  but[8].str_cnt=3;                //string font=3(toggle)
  but[8].offsetx=1;                //near no border x
  but[8].offsety=1;                //near no border y
  but[8].color0=0x0f;
  but[8].color1=0x2e;              //green
  but[8].color2=0xc0;              //deep green
  strcpy(but[8].str0,"REMOTE");
  strcpy(but[8].str1,"LOCAL");
  but[9].hlen=110;
  but[9].vlen=50;
  but[9].str_cnt=3;
  but[9].offsetx=1;
  but[9].offsety=1;
  but[9].color0=0x0f;
  but[9].color1=0x28;              //red
  but[9].color2=0x70;              //deep red
  strcpy(but[9].str0,"OFF");
  strcpy(but[9].str1,"ON");

  but[10].hlen=110;
  but[10].vlen=50;
  but[10].str_cnt=2;              //2 line strings
  strcpy(but[10].str0,"WINDOW");
  strcpy(but[10].str1,"ARC TEST");

  but[11].hlen=110;
  but[11].vlen=50;
  but[11].str_cnt=2;             // 2 line strings
  strcpy(but[11].str0,"TWT");
  strcpy(but[11].str1,"ARC TEST");

  but[12].hlen=110;
  but[12].vlen=50;
  but[12].str_cnt=2;             //2 line strings
  strcpy(but[12].str0,"FAULT");
  strcpy(but[12].str1,"RESET");

  for(i=2;i<7;i+=2)             //TX operation push buttons(ON)
  {
    but[i].hlen=60;
    but[i].vlen=40;
    but[i].str_cnt=1;           //1 line string
    but[i].color0=0x5a;         //light red
    but[i].color1=0x0c;         //rear red
    but[i].color2=0x70;         //deep red
    strcpy(but[i].str0,"ON");
  }

  for(i=3;i<8;i+=2)             //TX operation push button(OFF)
  {
    but[i].hlen=60;
    but[i].vlen=40;
    but[i].str_cnt=1;
    but[i].color0=0x1d;        //light gray
    but[i].color1=0x18;        //gray
    but[i].color2=0x14;        //deep gray
    strcpy(but[i].str0,"OFF");
  }

  for(i=16;i<23;i++)          //in SELF-TEST page
  {
    but[i].hlen=120;
    but[i].str_cnt=4;         //16*16 chinese character
    but[i].vlen=50;
  }

  strcpy(but[16].str0,"直流電源");
  strcpy(but[17].str0,"水冷系統");
  strcpy(but[18].str0,"氣冷系統");
  strcpy(but[19].str0,"門鎖系統");
  strcpy(but[20].str0,"溫度感應");
  strcpy(but[21].str0,"低壓電源");
  strcpy(but[22].str0,"其他");

  but[23].str_cnt=1;
  but[23].hlen=120;
  but[23].vlen=45;
  but[23].color0=0x0f;
  but[23].color1=0x4f;             //near blue
  but[23].color2=0x7f;             //deep blue
  strcpy(but[23].str0,"RETURN");

}

void init_seg()
{
  int i;
  for(i=0;i<50;i++)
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
  }
  seg[22].byte=5;
  seg[22].point=0;
  for(i=30;i<48;i++)  seg[i].scal=1.5;
  seg[48].scal=5;
  seg[0].scal=4;
  seg[1].scal=4;
  seg[4].scal=3;
  seg[5].scal=3;
  seg[8].scal=3;
  seg[9].point=1;
  seg[18].point=1;
  seg[2].point=1;
  seg[15].point=1;
  seg[5].point=1;
  seg[8].point=0;
  seg[6].point=1;
  seg[17].point=1;
  seg[11].point=1;
  seg[12].point=1;
  seg[13].point=1;
  seg[14].point=1;
  seg[11].scal=1.3;
  seg[12].scal=1.3;
  seg[13].scal=1.3;
  seg[14].scal=1.3;

  seg[11].bcolor=0x2b;               //orange
  seg[12].bcolor=0x2b;
  seg[13].bcolor=0x2b;
  seg[14].bcolor=0x2b;


/////////////////////////////

  if(TXMODE!=1)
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
    input[i].lcolor=0;
    input[i].color0=0x0f;             //upper-left color (near white)
    input[i].color1=0x2e;             //front color (green)
    input[i].color2=0xbf;             //down-right color (deep green)
    input[i].hlen=100;                 //highth
    input[i].vlen=40;                 //width
    input[i].offsetx=0;               //border x
    input[i].offsety=0;               //border y
    input[i].statue=-1;               //status
    input[i].str_cnt=1;               //type of string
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
    output[i].lcolor=0;
    output[i].color0=0x0f;
    output[i].color1=0x2e;
    output[i].color2=0xbf;
    output[i].hlen=100;
    output[i].vlen=40;
    output[i].offsetx=0;
    output[i].offsety=0;
    output[i].statue=-1;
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
    testm[i].str_cnt=1;            //show type(1 line 1 string)
    testm[i].tcolor=0;             //text color
    strcpy(testm[i].str0,testm_str[i]);
  }
  for(i=0;i<7;i++)
    butv[i+16]=1;                  //tytle button init status is off
    butv[23]=0;
}

void init_allv()
{
  int i;
  for(i=0;i<48;i++)
    ledv[i]=0;       //off
  for(i=0;i<40;i++)
    butv[i]=0;       //on
  for(i=16;i<23;i++)
    butv[i]=1;       //off
   butv[9]=1;
  for(i=0;i<50;i++)
    segv[i]=0;
  for(i=0;i<66;i++)
    inputv[i]=1;    //off
  for(i=0;i<24;i++)
    outputv[i]=1;   //off
}

void disp_a109(int statue)
{
    int i,x;
      x=40;
      for(i=33;i<37;i++)
      show_but(but[i],620+(i-33)*65-x,650,butv[i]);
      for(i=37;i<41;i++)
      show_but(but[i],620+(i-37)*65-x,700,butv[i]);
      if(seg_no1_old!=seg_no1)
	   {
	    setfillstyle(SOLID_FILL,0);        //black
	    gbar(510,300,1000,350);
	    settextstyle(0,0,2);
	    puttextxy(550+a109_lo[seg_no1]*16,330,a109_n[seg_no1],15);
	    seg_no1_old=seg_no1;
	   }
      show_seg(seg[48],570,360,a109_v[seg_no1],segve[48]);
    if(statue)
    {
      for(i=0;i<18;i++)
     {
	    settextstyle(1,0,1);
	    puttextxy(150,34+i*40,a109_dv[i],15);
	    puttextxy(230,34+i*40,a109_n[i],15);
	    show_seg(seg[i+30],50,30+i*40,a109_v[i],segve[i+30]);
       }
    show_but(but[41],900,650,butv[41]);
    show_but(but[42],900,700,butv[42]);
    }
else
    for(i=0;i<18;i++)
     show_seg(seg[i+30],50,30+i*40,a109_v[i],segve[i+30]);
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
	show_but(testm[k],x+j*offsetx,y+i*offsety,
	testmv[k]);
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
  outportb(0x3f8,12);
  outportb(0x3f9,0);
  outportb(0X3fb,0x0b);  //8.n.1
  outportb(0X3fc,0x02);
  outportb(0X3f9,0x0f);
}


void rx232()
{
  int i,j,k,buf;
  char str[20];
  unsigned char status,rxdata;
  TEMP temp;
  status=inportb(0x3fd);
  if(status&0x01)
  {
    rxdata=inportb(0x3f8);
    if(status&0x04)
    {
      if(rxdata==0x38)
	rxcnt=0;
    }
    else
    {
      if(rxcnt>=82)
	rxcnt=0;
      rxbuf[rxcnt]=rxdata;
      rxcnt++;
      if(rxcnt==82)
      {
	chksum=0;
	for(i=0;i<80;i++)
	   chksum+=rxbuf[i];
	temp.a[0]=rxbuf[80];
	temp.a[1]=rxbuf[81];
	if(chksum==temp.i)
	{
	  for(i=0;i<24;i++)
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k] & bit_trans[j] )
	      outputv[outputv_tbl[i]]=1;
	    else
	      outputv[outputv_tbl[i]]=0;
	  }
	  ledv[ 0]=outputv[23]^1;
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

	  butv[8]=outputv[16]^0;
	  butv[9]=outputv[17]^0;

	  rxbuf[4]=rxbuf[4]^1;
	  for(i=0;i<68;i++)
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k+3] & bit_trans[j] )
	      inputv[inputv_tbl[i]]=1;
	    else
	      inputv[inputv_tbl[i]]=0;
	  }

	  for(i=0;i<16;i++)
	  {
	    k=i/8;
	    j=i%8;
	    if( rxbuf[k+12] & bit_trans[j] )
	      ledv[ledv_tbl[i]]=1;
	    else
	      ledv[ledv_tbl[i]]=0;
	  }


	  temp.a[0]=rxbuf[14];
	  temp.a[1]=rxbuf[15];
	  segv[21]=temp.i;

///////jong   a109 threshold adjust
	  for(i=0;i<18;i++)
	  {
	    temp.a[0]=rxbuf[16+i*2];
	    temp.a[1]=rxbuf[17+i*2];
	    segv[i+30]=temp.i;
      }

	  for(i=0;i<15;i++)
	  {
	    temp.a[0]=rxbuf[48+i*2];
	    temp.a[1]=rxbuf[49+i*2];
	    buf=segv_buf[i]-temp.i;
	    if(buf>1 || buf< -1)
	      segv_buf[i]=temp.i;

	    if(i==13)
	      buf=2048-segv_buf[i];    //change to negative value(-15V)
	    else
	      buf=segv_buf[i]-2048;

	    if(buf<0)  buf=0;
	    segv[i]=long(buf)*segv_scal[i]/2048L+segv_offset[i];   //0
	    segve[i]=0;
	    if((segv[i]<segv_local[2*i]) || (segv[i]>segv_local[2*i+1]))
	      segve[i]=1;

	    if(i<=5 || i==8)
	    {
	     if(outputv[21]==1) segve[i]=0;
	    }
	    if(i==2 || i==3 || i==8)
	    {
	     if(outputv[18]==1) segve[i]=0;
	    }
	    if(i==6 || i==7 || i==9)
	    {
	     if(outputv[22]==1) segve[i]=0;
	    }
	  }

///////////////    A101 TO SELF_TEST   /////////////////////////////////
	  testmvb[0]=inputv[31];
	  testmvb[1]=inputv[25];
	  testmvb[2]=inputv[32];
	  testmvb[3]=inputv[24];

if (TXMODE==0)    //ATBM
   {
	  testmvb[4]=inputv[46];
	  testmvb[5]=inputv[47];
	  testmvb[6]=inputv[39];
	  testmvb[7]=inputv[40];
	  testmvb[8]=inputv[41];
	  testmvb[9]=inputv[33];

	  testmvb[10]=inputv[34];
	  testmvb[11]=inputv[27];
	  testmvb[12]=inputv[28];
	  testmvb[13]=inputv[29];
	  testmvb[14]=inputv[21];

	  testmvb[15]=inputv[22];
	  testmvb[16]=inputv[23];
	  testmvb[17]=inputv[15];
	  testmvb[18]=inputv[16];

	  testmvb[19]=inputv[51];
	  testmvb[20]=inputv[52];
	  testmvb[21]=inputv[53];
	  testmvb[22]=inputv[45];
	  testmvb[23]=inputv[35];

	  testmvb[24]=inputv[9];
	  testmvb[25]=inputv[10];
	  testmvb[26]=inputv[11];
	  testmvb[27]=inputv[5];
	  testmvb[28]=inputv[65];

	  testmvb[29]=inputv[20];
	  testmvb[30]=inputv[3];
	  testmvb[31]=inputv[59];
	  testmvb[32]=inputv[17];
	  testmvb[33]=inputv[4];
  }
else if (TXMODE==1)     //TX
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
/////////////////////////////////////////////////////////////////
	}
      }
    }
  }
}

void read_segscal()
{
int i;  
fpscal=fopen("c:\\tc\\cpp\\seg_scal.txt","r");
  if(fpscal==NULL)
  {
    printf("\n\n    cannot open seg_scal.txt ");
    getch();
    exit(0);
  }
  for(i=0;i<24;i++)
     fscanf(fpscal,"%d",&segv_scal[i]);
}

void write_segscal()
{
int i;
fpscal=fopen("c:\\tc\\cpp\\seg_scal.txt","w");
for(i=0;i<24;i++)
 fprintf(fpscal,"%d\n",segv_scal[i]);
}
void draw_hline(int x1,int y1,int x2,int y2)
{
  setcolor(0);                          //黑
line(x1,y1,x2,y2);                    //中央線
  setfillstyle(SOLID_FILL,0x0F);
  gbar(x1,y1+1,x2,y2+3);
  setfillstyle(SOLID_FILL,0x2B);
  line(x1,y1+4,x2,y2+4);
  gbar(x1,y1+5,x2,y2+7);
  setfillstyle(SOLID_FILL,0x00);
  gbar(x1,y1+8,x2,y2+10);
}
void draw_vline(int x1,int y1,int x2,int y2)
{
  setcolor(0);                          //黑
  line(x1,y1,x2,y2);                 //中央線
  setfillstyle(SOLID_FILL,0x0F);
  gbar(x1+1,y1,x2+3,y2);
  setfillstyle(SOLID_FILL,0x2B);
  line(x1+4,y1,x2+4,y2);
  gbar(x1+5,y1,x2+7,y2);
  setfillstyle(SOLID_FILL,0x00);
  gbar(x1+8,y1,x2+10,y2);
}


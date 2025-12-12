char bit_trans[8]={ 1,2,4,8,16,32,64,128 };    //位元轉換對照表
char bit_transo[8]={ 128,64,32,16,8,4,2,1 };    //位元轉換對照表
char disp_trans[12]={ 0x3f,0x06,0x5b,0x4f,     //數值對換成要顯示的8個bits
                      0x66,0x6d,0x7d,0x27,
                      0x7f,0x6f,0x00,0x40 };           //10:全都不畫；11:畫－

typedef struct segment{            //表頭
        int locx;                  //x 的位置
        int locy;                  //y 的位置
        int wx;
        int wy;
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
        int numbuf[8];             //記錄每一位數字
        int firstp;                //0:小數點第一次畫
        int errbuf;                //警示比對的旗標(0:表無警示)
        int type;
        } SEGMENT;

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
        int type;
        int bkcolor;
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
union STEMP                        //同位址設定
   {
     unsigned char a[2];          //2個字串(bytes)
     int i;                       //2個bytes
   };

typedef struct msdp{
        unsigned int v0;
        unsigned int v1;
        unsigned int v2;
        unsigned int a0;
        unsigned int a1;
        unsigned int a2;
        unsigned int kw;
        unsigned int leakage;
        unsigned int kvar;
        unsigned int pf;
        unsigned int kva;
        unsigned int hz;
        unsigned int kwh;
        } MSDP;

union MS
   {
     unsigned char a[26];
     MSDP msd;
   };
typedef struct sdata{
        char status;
        unsigned char c[4];
        struct date cur_d; //int da_year,char da_day,char da_mon      ;4b
        struct time cur_t; //uchar ti_min,ti_hour,ti_hund,ti_sec      ;4b
        } SDATA;

char a109_si[][10]=  {
                      "[ 1.56V]",          //+5V  低壓電源 B
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[*3.50V]",          //燈絲電壓過低 
                      "[      ]",
                      "[      ]",
                      "[ 8.02V]",          //+25V 低壓電源 B
                      "[-5.00V]",          //-15V 低壓電源 B
                      "[ 1.56V]",          //+5V  低壓電源 A 
                      "[ 5.00V]",          //+15V 低壓電源 A 
                      "[      ]",
                      "[ 8.02V]",          //+25V 低壓電源 A
                      "[-5.00V]",          //-15V 低壓電源 A
                      "[ 5.00V]",          //+15V 低壓電源 B
                      "[      ]",

                      "[      ]",
                      "[ 5.20V]",          //行波管電弧
                      "[ 4.35V]",          //脈波過寬
                      "[ 4.72V]",          //平均體電流
                      "[*3.50V]",          //偏壓過低
                      "[ 4.17V]",          //高壓過高
                      "[ 3.00V]",          //高壓電流過大
                      "[      ]",
                      "[      ]",
                      "[ 1.20V]",          //峰值體電流
                      "[*1.50V]",          //導波管電弧
                      "[ 5.00V]",          //工作比過大
                      "[ 1.50V]",          //駐波比過高
                      "[*3.00V]",          //真空離子電流
                      "[      ]",
                      "[*3.62V]",          //高壓過低 

                      "[ 120 S]",          //續活時間
                      "[ 330 S]",          //暖機計時
                      "[   3 S]",          //CVPS穩定時間
                      "[   5 S]",          //PSP5ISO穩定時間
                      "[  10 S]",          //故障邏輯燈泡致能時間
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
                      "[      ]",
		      };

char a109_n[][50]={
		      "+5V  低壓電源 B (+5V LVPSB)",
		      "備用",
		      "備用",
		      "備用",
		      "燈絲電壓過低(LOW FIL. VOLTAGE)",
		      "備用",
		      "備用",
		      "+25V 低壓電源 B (+25V LVPSB)",
		      "-15V 低壓電源 B (-15V LVPSB)",
		      "+5V  低壓電源 A (+5V LVPSA)",
		      "+15V 低壓電源 A (+15V LVPSA)",
		      "備用",
		      "+25V 低壓電源 A (+25V LVPSA)",
		      "-15V 低壓電源 A (-15V LVPSA)",
		      "+15V 低壓電源 B (+15V LVPSB)",
		      "備用",

		      "備用",
		      "行波管電弧(PEAK CATHODE CURRENT)",
		      "脈波過寬(WIDE PULSE WIDTH)",
		      "平均體電流(AVE. BODY CURRENT)",
		      "偏壓過低(LOW BIAS VOLTAGE)",
		      "高壓過高(HVPS HIGH)",
		      "高壓電流過大(HVPS OVER CURRENT)",
		      "備用",
		      "備用",
		      "峰值體電流(PEAK BODY CURRENT)",
		      "導波管電弧(WINDOW ARC)",
		      "工作比過大(EXCESS DUTY CYCLE)",
		      "駐波比過高(HIGH REF. POWER)",
		      "真空離子電流(VAC-ION CURRENT)",
		      "備用",
                      "高壓過低(HVPS LOW)",

		      "U23 續活時間(KEEP ALIVE TIMER)",
		      "U22 暖機計時(WARM UP TIMER)",
		      "U24 CVPS穩定時間(P.S. STEADY TIME)",
		      "U25 PSP5ISO穩定時間(P.S. STEADY TIME)",
		      "U27 故障邏輯燈泡致能時間(F/L LAMP TIMER)",
		      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用",
                      "備用"
                        };

int a109_tbl[48]={ 0 ,7 ,8 ,14,9 ,12,13,10,4 ,1 ,2 ,3 ,5 ,6 ,11,15,  //顯示的順序
		   17,19,18,20,21,22,31,25,26,27,28,29,16,23,24,30,
		   33,32,34,35,36,37,38,39,40,41,42,43,44,45,46,47 };

//int a109_tbl[48]={ 0 ,1 ,2 , 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,
//		   16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,
//		   32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47 };

char sdata_str[][40]={
                        "本機/遙控",
                        "假負載/天線",
                        "戰備短路",
                        "輻射",
                        "撬棍擊發",
                        "燈絲半載",
                        "待命",
                        "輻射備便",
                        "燈絲電源",
                        "離子泵電流",
                        "離子泵電壓",
                        "螺管電源",
                        "負偏壓電源",
                        "高壓控制器",
                        "撬棍開關",
                        "高壓短路開關",
                        "低壓短路開關",
                        "門鎖開關",
                        "環控",
                        "溫度",
                        "濕度",
                        "故障",
                        "微波負載",
                        "遙控重置",
                        "燈絲半載",
                        "待命模式",
                        "正常模式",
                        };

#if (TXMODE == 1)                            //TX
char inputstr[][10]={                        //A101輸入群組名稱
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

#elif (TXMODE == 0)
char inputstr[][16]={
  "EXT INT1" ,"EXT INT2" ,"BSC EN"  ,"CB RDY"  ,"LV SW"   ,"SOL"    ,
  "NOT FLT"  ,"LOAD"     ,"ANT"     ,"ION PS"  ,"FIL"     ,"BIAS"   ,
  "+25V PSB" ,"+15V PSB" ,"RAD ON"  ,"PA DIL"  ,"PA DIR"  ,"HV SW"  ,
  "GRID"     ,"+5V PSB"   ,"HVC"     ,"HVC AF"  ,"HV DIL"  ,"HV DIR" ,
  "+25V PSA"  ,"+15V PSA" , "-15V PSB" ,"HVUP AF" ,"HVDN AF" ,"TWT AF" ,
  "PLS INH"  ,"+5V PSA"   ,"-15V PSA" ,"SCR WF"  ,"MW WF"     ,"PA HUM" ,
  "REM RST"  ,"RF LOAD"  ,"HV INH"  ,"TWT WF"  ,"ISO WF"   ,"BUCK WF"  ,
  "NORMAL"   ,"BAT SHRT" ,"LOC RST" ,"HV AT"   ,"XFMR WF" ,"CHK WF" ,
  "REMOTE"   ,"KA MODE"  ,"STANDBY" ,"WT"      ,"HV HUM"  ,"PA AT"  ,
  "HV OFF"   ,"PLS ON"   ,"PLS OFF" ,"HV LOW"  ,"HV HI"   ,"WG PRES",
  "PWR ON"   ,"PWR OFF"  ,"HV ON"   ,"CB FIRD" ,"ION I SP","ION I"  };

char testm_str[40][16]={
  "+5V PSB","-15V PSB" ,"+25V PSB","+15V PSB","+5V PSA","-15V PSA","+25V PSA","+15V PSA", //8
  "XFMR WF","CHK WF"   ,"TWT WF"  ,"ISO WF"  ,"BK WF"  ,"SCR WF","MW WF",    //7
  "HVUP AF"  ,"HVDN AF" ,"TWT AF" , "HVC AF",                       //4
  "HV DIL" ,"HV DIR"   ,"PA DIL"  ,"PA DIR" ,                       //4
  "WT"     ,"HV HUM"   ,"PA AT"   ,"HV AT"  , "PA HUM",             //5
  "ION PS" ,"FIL","BIAS","SOL PS" ,"ION I"  ,                       //5
  "HVC"    ,"CB RDY"   ,"WG PRES" ,"HV SW"  ,"LV SW","LOAD"  };     //5

int testm_strcnt[8]={ 0,8,15,19,23,28,33,39 };
int testmvb[39];
int testmvb_k[39]={  0,0,0,0,0,0,0,0,
                     0,0,0,0,0,0,0,
                     0,0,0,0,
                     0,0,0,0,
                     0,0,0,0,0,
                     0,1,1,0,0,
                     0,0,0,0,0,0  };
#define TEST_NO 39
int input_red[7]={ 10,11,30,38,57,58,63 };
#define RED_LED 7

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
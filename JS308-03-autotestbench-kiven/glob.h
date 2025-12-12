
int in_opcnt;
int out_opcnt;
int txcnt;
int txbyte ;
char txdata[10];



DynamicArray<Byte> btx;

unsigned char rxbufx[300];
int in_value[68];
int out_value[24];
int in_mode[68];
int out_mode[24];
int a109_v[48];
int a109_s[48];
int shorte[100];

unsigned char inpbyte[20];
unsigned char inpbyteb[20];
unsigned char outbyte[20];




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





char eoutputstr[][20]=
  {
    "SUB SY"         , "LVPS EN"           ,
    "DR INT"         , "EXT INT"           ,
    "ION I"          , "COOLING"           ,
    "LOAD"           , "ANT"               ,
    "KA MODE"        , "RAD ON"            ,
    "NORMAL"         , "STANDBY"           ,
    "F/L EN"         , "NOT RST"           ,
    "CB FIRD"        , "FAULT"             ,
    "LOCAL"          , "BAT SHRT"          ,
    "PLS ON"         , "PLS EN"            ,
    "HV RDY"         , "HV ON"             ,
    "PWR EN"         , "PWR ON"            ,
  };

char einputstr[][20]=
  {
    "EXT INT1"       , "EXT INT2"          ,
    "BSC EN"         , "CB RDY"            ,
    "LV SW"          , "SOL"               ,
    "NOT FIL"        , "LOAD"              ,
    "ANT"            , "ION PS"            ,
    "FIL"            , "BIAS"              ,
    "+25V PSA"       , "+15V PSA"          ,
    "RAD ON"         , "PA DIL"            ,
    "PA DIR"         , "HV SW"             ,
    "GRID"           , "+5V PSA"           ,
    "HVC"            , "HVC AF"            ,
    "HV DIL"         , "HV DIR"            ,
    "+25V PSB"       , "+15V PSB"          ,
    "-15V PSA"       , "HVUP AF"           ,
    "HVDN AF"        , "TWT AF"            ,
    "PLS INH"        , "+5V PSB"           ,
    "-15V PSB"       , "SCR WF"            ,
    "SAF"            , "PA HUM"            ,
    "REM RST"        , "RF LOAD"           ,
    "HV INH"         , "TWT WF"            ,
    "MW WF"          , "BK WF"             ,
    "NORMAL"         , "BAT SHRT"          ,
    "LOC RST"        , "HV AT"             ,
    "XFMR WF"        , "CHK WF"            ,
    "REMOTE"         , "KA MODE"           ,
    "STANDBY"        , "WT"                ,
    "HV HUM"         , "PA AT"             ,
    "HF OFF"         , "PLS ON"            ,
    "PLS OFF"        , "HV LOW"            ,
    "HV HI"          , "WG PRES"           ,
    "PWR ON"         , "PWR OFF"           ,
    "HV ON"          , "CB FIRD"           ,
    "ION I SP"       , "ION I"             ,
  };

char outputstr[][20]=
  {
    "次系統"         , "低壓致能"          ,
    "門鎖"           , "外門鎖"            ,
    "離子電流"       , "冷卻系統"          ,
    "負載"           , "天線"              ,
    "待命模式"       , "輻射啟動"          ,
    "正常模式"       , "備便模式"          ,
    "偵錯邏輯致能"   , "無重置"            ,
    "短撬開關觸發"   , "故障"              ,
    "本機模式"       , "戰備短路"          ,
    "脈波啟動"       , "脈波致能"          ,
    "高壓預備"       , "高壓啟動"          ,
    "電源致能"       , "電源啟動"          ,
  };

char inputstr[][20]=
  {
    "外門鎖備用1"    , "外門鎖備用2"       ,
    "BSC 致能"       , "短撬開關預備"      ,
    "低壓短路開關"   , "螺管電壓"          ,
    "無故障"         , "負載"              ,
    "天線"           , "離子電源"          ,
    "燈絲電壓"       , "偏壓"              ,
    "+25V 電源A"     , "+15V 電源A"        ,
    "輻射啟動"       , "後級放大左門"      ,
    "後級放大右門"   , "高壓短路開關"      ,
    "柵極電壓"       , "+5V 電源A"         ,
    "高壓控制器"     , "高壓控制器氣"      ,
    "高壓櫃左門鎖"   , "高壓櫃右門鎖"      ,
    "+25V 電源B"     , "+15V 電源B"        ,
    "-15V 電源A"     , "高壓櫃上方氣"      ,
    "高壓櫃下方氣"   , "行波管氣流"        ,
    "脈波抑制"       , "+5V 電源B"         ,
    "-15V 電源B"     , "矽控整流器水"      ,
    "氣流備用"       , "後級放大濕度"      ,
    "遙控重置"       , "微波負載"          ,
    "高壓抑制"       , "行波管水流"        ,
    "微波器水流"     , "降壓開關水流"      ,
    "正常模式"       , "戰備短路"          ,
    "本機重置"       , "高壓箱櫃氣溫"      ,
    "變壓器水流"     , "扼流器水流"        ,
    "遙控"           , "待命模式"          ,
    "備便模式"       , "水流溫度"          ,
    "高壓箱櫃濕度"   , "後級放大氣溫"      ,
    "高壓關閉"       , "脈波開啟"          ,
    "脈波關閉"       , "高壓過低"          ,
    "高壓過高"       , "導波管壓力"        ,
    "電源開啟"       , "電源關閉"          ,
    "高壓開啟"       , "短撬開關觸發"      ,
    "離子電流備用"   , "離子電流"          ,
  };

int in_type[66]=
  {
    0,0,0,0,0,0,
    0,1,1,0,2,2,
    0,0,1,0,0,0,
    0,0,0,0,0,0,
    0,0,0,0,0,0,
    2,0,0,0,0,0,
    1,1,2,0,0,0,
    0,1,1,0,0,0,
    1,0,0,0,0,0,
    1,1,1,2,2,0,
    1,1,1,2,0,0,
  };
int out_type[24]=
  {
    0,0,
    0,0,
    2,0,
    1,1,
    0,1,
    0,0,
    0,1,
    2,2,
    1,1,
    0,0,
    0,0,
    0,0,
  };


char a109_si[][10]=  {
                      "  1.50 ",
                      "       ",
                      "       ",
                      "       ",
                      "  3.74 ",
                      "       ",
                      "       ",
                      "  5.29 ",
                      " -4.95 ",
                      "  1.50 ",
                      "  4.76 ",
                      "       ",
                      "  5.29 ",
                      " -4.95 ",
                      "  4.76 ",
                      "       ",
                      "       ",
                      "  5.00 ",
                      "  5.30 ",
                      "  5.90 ",
                      "  3.72 ",
                      "  4.07 ",
                      "  4.80 ",
                      "       ",
                      "       ",
                      "  1.50 ",
                      "  2.90 ",
                      "  5.50 ",
                      "  4.70 ",
                      "  2.50 ",
                      "       ",
                      "  3.60 ",

                      "  120  ",
                      "  330  ",
                      "    1  ",
                      "    1  ",
                      "   10  ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
                      "       ",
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


char tinp_v[]=
   {
      8, 9,10,11,12,13,14,15,
     65,16,62,63,64,66,67,68,
     69,70,71,23.24,25,26,27,
     28,29,30,31,32,33,34,35,
     36,37,38,39,40,41,42,43,
     44,45,46,47,48,49,50,51,
     52,53,54,55,56,57,58,59,
     60,61
   };




char tinp_str[][16]={
        "Q95AD0001",
        "Q95AD0002",
        "Q95AD0004",
        "Q95AD0008",
        "Q95AD0010",
        "Q95AD0020",
        "Q95AD0040",
        "Q95AD0080",
//
        "Q95AD0101",
        "Q95AD0102",
        "Q95AD0104",
        "Q95AD0108",
        "Q95AD0110",
        "Q95AD0120",
        "Q95AD0140",
        "Q95AD0180",
//
        "Q95AD0201",
        "Q95AD0202",
        "Q95AD0204",
        "Q95AD0208",
        "Q95AD0210",
        "Q95AD0220",
        "Q95AD0240",
        "Q95AD0280",
//
        "Q95AD0301",
        "Q95AD0302",
        "Q95AD0304",
        "Q95AD0308",
        "Q95AD0310",
        "Q95AD0320",
        "Q95AD0340",
        "Q95AD0380",
//
        "Q95AD0401",
        "Q95AD0402",
        "Q95AD0404",
        "Q95AD0408",
        "Q95AD0410",
        "Q95AD0420",
        "Q95AD0440",
        "Q95AD0480",
//
        "Q95AD0501",
        "Q95AD0502",
        "Q95AD0504",
        "Q95AD0508",
        "Q95AD0510",
        "Q95AD0520",
        "Q95AD0540",
        "Q95AD0580",
//
        "Q95AD0601",
        "Q95AD0602",
        "Q95AD0604",
        "Q95AD0608",
        "Q95AD0610",
        "Q95AD0620",
        "Q95AD0640",
        "Q95AD0680",
//
        "Q95AD0701",
        "Q95AD0702",
        "Q95AD0704",
        "Q95AD0708",
        "Q95AD0710",
        "Q95AD0720",
        "Q95AD0740",
        "Q95AD0780",
//
        "Q95AD0801",
        "Q95AD0802",
        "Q95AD0804",
        "Q95AD0808",
        "Q95AD0810",
        "Q95AD0820",
        "Q95AD0840",
        "Q95AD0880",
//
        "Q95AD0901",
        "Q95AD0902",
        "Q95AD0904",
        "Q95AD0908",
        "Q95AD0910",
        "Q95AD0920",
        "Q95AD0940",
        "Q95AD0980",
//
        "Q95AD0A01",
        "Q95AD0A02",
        "Q95AD0A04",
        "Q95AD0A08",
        "Q95AD0A10",
        "Q95AD0A20",
        "Q95AD0A40",
        "Q95AD0A80",
//
        "Q95AD0B01",
        "Q95AD0B02",
        "Q95AD0B04",
        "Q95AD0B08",
        "Q95AD0B10",
        "Q95AD0B20",
        "Q95AD0B40",
        "Q95AD0B80", }        ;
//









char  TINP_STR[][60]={
       "0.0 POWER_ON_IF       DS1  C2JP1-01---XJP1-07",
       "0.1 POWER_OFF_IF      DS2  C2JP1-02---XJP1-08",
       "0.2 HV_ON_IF          DS3  C2JP1-03---XJP1-09",
       "0.3 HV_OFF_IF         DS4  C2JP1-04---XJP1-10",
       "0.4 PULSING_ON_IF     DS5  C2JP1-05---XJP1-11",
       "0.5 PULSING_OFF_IF    DS6  C2JP1-06---XJP1-12",
       "0.6 LOCAL_CTL_IF      DS7  C2JP1-07---XJP1-13",
       "0.7 BATTLE_SHORT_IF   DS11 C2JP1-08---XJP1-14",
       "7.1 WINDOW_ARC_TEST        C2JP1-32---XJP1-15",
       "1.0 LL_TF_RST_IF      DS12 C2JP1-09---XJP1-16",
       "6.6 EMER_OFF_IF            C2JP1-29---XJP1-37",
       "6.7 FAULT_SIGNAL_IF        C2JP1-30---XJP1-38",
       "7.0 RADIATION_ON_IF        C2JP1-31---XJP1-39",
       "7.2 RESERVE                C2JP1-33---XJP1-80",
       "7.3 RESERVE                C2JP1-34---XJP1-81",
       "7.4 RESERVE                C2JP1-35---XJP1-82",
       "7.5 RESERVE                C2JP1-36---XJP1-83",
       "7.6 RESERVE                C2JP1-37---XJP1-84",
       "7.7 RESERVE                C2JP1-38---XJP1-85",
       "1.7 GRID_PS1_NORM_IF  DS21 C2JP2-01---XJP1-40",
       "2.0 GRID_PS2_NORM_IF  DS22 C2JP2-02---XJP1-41",
       "2.1 BEAM_REG_1_IF     DS23 C2JP2-03---XJP1-42",
       "2.2 BEAM_REG_2_IF     DS24 C2JP2-04---XJP1-43",
       "2.3 SUB_SYSNORM0_IF   DS25 C2JP2-05---XJP1-44",
       "2.4 SUB_SYSNORM1_IF   DS26 C2JP2-06---XJP1-45",
       "2.5 WG_SW_L_POS_IF    DS29 C2JP2-07---XJP1-46",
       "2.6 WG_SW_A_POS_IF    DS30 C2JP2-08---XJP1-47",
       "2.7 EX_RAD_INTK1_IF   DS31 C2JP2-09---XJP1-48",
       "3.0 EX_RAD_INTK2_IF   DS32 C2JP2-10---XJP1-49",
       "3.1 CROWBAR_FIRED_IF  DS34 C2JP2-11---XJP1-50",
       "3.2 EX_ION_CURR1_IF   DS35 C2JP2-12---XJP1-51",
       "3.3 EX_ION_CURR2_IF   DS36 C2JP2-13---XJP1-52",
       "3.4 WG_PRESS_IF       DS39 C2JP2-14---XJP1-53",
       "3.5 WATER_TEMP_IF     DS40 C2JP2-15---XJP1-54",
       "3.6 AIR_TEMP0_IF      DS41 C2JP2-16---XJP1-55",
       "3.7 AIR_TEMP1_IF      DS42 C2JP2-17---XJP1-56",
       "4.0 AIR_TEMP2_IF      DS43 C2JP2-18---XJP1-57",
       "4.1 HVPS_IF           DS44 C2JP2-19---XJP1-58",
       "4.2 TWT_1_IF          DS45 C2JP2-20---XJP1-59",
       "4.3 TWT_2_IF          DS46 C2JP2-21---XJP1-60",
       "4.4 MW_COMP_IF        DS47 C2JP2-22---XJP1-61",
       "4.5 EXTRA1_IF         DS48 C2JP2-23---XJP1-62",
       "4.6 EXTRA2_IF         DS49 C2JP2-24---XJP1-63",
       "4.7 HVPS_CAB_IF       DS50 C2JP2-25---XJP1-64",
       "5.0 BEAM_BOOSTER_IF   DS51 C2JP2-26---XJP1-65",
       "5.1 FPA_CAB_IF        DS52 C2JP2-27---XJP1-66",
       "5.2 TWT1_IF           DS53 C2JP2-28---XJP1-67",
       "5.3 TWT2_IF           DS54 C2JP2-29---XJP1-68",
       "5.4 EXTRA_IF          DS55 C2JP2-30---XJP1-69",
       "5.5 DOOR1_IF          DS56 C2JP2-31---XJP1-70",
       "5.6 DOOR2_IF          DS57 C2JP2-32---XJP1-71",
       "5.7 DOOR3_IF          DS58 C2JP2-33---XJP1-72",
       "6.0 DOOR4_IF          DS59 C2JP2-34---XJP1-73",
       "6.1 ION_1_NORM_IF     DS60 C2JP2-35---XJP1-74",
       "6.2 ION_2_NORM_IF     DS61 C2JP2-36---XJP1-75",
       "6.3 CROWBAR_RDY_IF    DS64 C2JP2-37---XJP1-76",
       "6.4 SOL1_CURR_NORM_IF DS65 C2JP2-38---XJP1-77",
       "6.5 SOL2_CURR_NORM_IF DS66 C2JP2-39---XJP1-78",
       "0.0 PROG_SLECT_A1          C1JP3-43---XJP6-TB",
       "0.1 PROG_SLECT_A2          C1JP3-44---XJP6-TB",
       "0.2 PROG_SLECT_A3          C1JP3-45---XJP6-TB",
       "0.3 RESERVE(HI SPEED)      C4JP1-45---XJP2-90",
       "0.4 CROWBAR FIRED          C4JP1-46---XJP2-91",
       "1.1 NORMAL_MODE_IF   DS10 +C2JP1-11---XJP1-21",
       "1.2 STDBY_MODE_IF    DS9  +C2JP1-13---XJP1-23",
       "1.3 KEEP_ALIVE_IF    DS8  +C2JP1-15---XJP1-25",
       "1.4 REMOTE_F_RST_IF  DS13 +C2JP1-17---XJP1-27",
       "1.5 LOAD_ANT_SEL_IF  DS14 +C2JP1-19---XJP1-29",
       "1.6 PULSE_ENABLED_IF DS15 +C2JP1-21---XJP1-31"};


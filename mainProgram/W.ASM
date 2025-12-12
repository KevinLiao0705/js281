;2010,8,30 add test funtion


TIME0_K         EQU -10000
TIME_BASE_K     EQU 181



TIMER_ADDR      EQU 0100H
ADIN_ADDR       EQU 0300H
ADSET_ADDR      EQU 0400H
RXBUF_ADDR      EQU 0500H
TXDATA_ADDR     EQU 0600H

TIMER_SET_ADDR  EQU ADSET_ADDR+80
MASK_ADDR       EQU ADSET_ADDR+120

SET_EADR        EQU 0100H


CS00_ADDR       EQU 8000H
CS01_ADDR       EQU 8001H
CS02_ADDR       EQU 8002H
CS03_ADDR       EQU 8003H
CS04_ADDR       EQU 8004H
CS05_ADDR       EQU 8005H
CS06_ADDR       EQU 8006H
CS07_ADDR       EQU 8007H

CS08_ADDR       EQU 8800H
CS09_ADDR       EQU 8801H
CS10_ADDR       EQU 8802H
CS11_ADDR       EQU 8803H
CS12_ADDR       EQU 8804H
CS13_ADDR       EQU 8805H
CS14_ADDR       EQU 8806H
CS15_ADDR       EQU 8807H

CS16_ADDR       EQU 9000H
CS17_ADDR       EQU 9001H
CS18_ADDR       EQU 9002H
CS19_ADDR       EQU 9003H
CS20_ADDR       EQU 9004H
CS21_ADDR       EQU 9005H
CS22_ADDR       EQU 9006H
CS23_ADDR       EQU 9007H


RC574           REG P2.1
A0574           REG P2.0
ADS1_ADDR       EQU C000H       ;11000000B
ADS2_ADDR       EQU C400H       ;11000100B
ADS3_ADDR       EQU C800H       ;11001000B
ADS4_ADDR       EQU CC00H       ;11001100B
ADS5_ADDR       EQU D000H       ;11010000B
ADS6_ADDR       EQU D400H       ;11010100B
ADS7_ADDR       EQU D800H       ;11011000B
ADS8_ADDR       EQU DC00H       ;11011100B
ADS9_ADDR       EQU E000H       ;11100000B
ADS10_ADDR      EQU E400H       ;11100100B
ADS11_ADDR      EQU E800H       ;11101000B
ADS12_ADDR      EQU EC00H       ;11101100B
ADS13_ADDR      EQU F000H       ;11110000B
ADS14_ADDR      EQU F400H       ;11110100B
ADS15_ADDR      EQU F800H       ;11111000B
ADS16_ADDR      EQU FC00H       ;11111100B




OUT0_ADDR       EQU CS09_ADDR
OUT1_ADDR       EQU CS10_ADDR
OUT2_ADDR       EQU CS11_ADDR
OUT3_ADDR       EQU CS12_ADDR
OUT4_ADDR       EQU CS13_ADDR
OUT5_ADDR       EQU CS14_ADDR
LOUT0_ADDR      EQU CS15_ADDR
LOUT1_ADDR      EQU CS16_ADDR
LOUT2_ADDR      EQU CS17_ADDR
LOUT3_ADDR      EQU CS18_ADDR
LOUT4_ADDR      EQU CS19_ADDR
LOUT5_ADDR      EQU CS23_ADDR
COUT0_ADDR      EQU CS20_ADDR


KEY_ADDR        EQU CS00_ADDR
INP0_ADDR       EQU CS01_ADDR
INP1_ADDR       EQU CS02_ADDR
INP2_ADDR       EQU CS03_ADDR
INP3_ADDR       EQU CS04_ADDR
INP4_ADDR       EQU CS05_ADDR
INP5_ADDR       EQU CS06_ADDR
INP6_ADDR       EQU CS07_ADDR
INP7_ADDR       EQU CS08_ADDR
XINP0_ADDR      EQU CS21_ADDR
XINP1_ADDR      EQU CS22_ADDR


;TXDATA PAC
;ID       1   BYTE  = 38H     ;COMMAND
;OUTPUT   3   BYTE
;INPUT    9   BYTE
;TIMER    5*2
;CHKSUM   2   BYTE
;TOTAL    25  BYTE

;ID       1   BYTE  = 49H     ;COMMAND
;ADINPUT  40  BYTE
;CHKSUM   2   BYTE
;TOTAL    43  BYTE

;ID       1   BYTE  = 97H     ;COMMAND
;ADSET1   80  BYTE
;CHKSUM   2   BYTE
;TOTAL    83  BYTE

;EADCH00:+5V LVPS            ;>SET HI    NORMAL HI
;EADCH01:PEAK CATHODE CURRENT;>SET HI    NORMAL LOW
;EADCH02:WIDE PULSE WIDTH    ;>SET HI    NORMAL LOW
;EADCH03:AVE BODY CURRENT    ;>SET HI    NORMAL LOW
;EADCH04:LOW BIPS VOLTAGE    ;>SET LOW   NORMAL LOW
;EADCH05:HVPS HIGH           ;>SET HI    NORMAL LOW
;EADCH06:HVPS OVER CURRENT   ;>SET HI    NORMAL LOW
;EADCH07:+25V LVPS           ;>SET HI    NORMAL HI
;EADCH08:-15V LVPS           ;>SET HI    NORMAL LOW    <BE SURE
;EADCH09:PEAK BODY CURRENT   ;>SET HI    NORMAL LOW
;EADCH10:WINDOW ARC          ;>SET LOW   NORMAL LOW
;EADCH11:A                   ;>SET HI    NORMAL LOW
;EADCH12:HIGH REF POWER      ;>SET HI    NORMAL LOW
;EADCH13:VAC-ION CURRENT     ;>SET LOW   NORMAL LOW
;EADCH14:+15V LVPS           ;>SET HI    NORMAL HI
;EADCH15:HVPS LOW            ;>SET LOW   NORMAL LOW
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;EADCH00:+5V LVPS            ;>SET HI    NORMAL HI
;EADCH01:PEAK CATHODE CURRENT;>SET HI    NORMAL LOW
;EADCH02:WIDE PULSE WIDTH    ;>SET HI    NORMAL LOW
;EADCH03:AVE BODY CURRENT    ;>SET HI    NORMAL LOW
;EADCH04:LOW BIPS VOLTAGE    ;>SET HI    NORMAL LOW
;EADCH05:HVPS HIGH           ;>SET HI    NORMAL LOW
;EADCH06:HVPS OVER CURRENT   ;>SET HI    NORMAL LOW
;EADCH07:RADIATION ON        ;>SET HI    NORMAL HI
;EADCH08:-15V LVPS NORMAL    ;>SET HI    NORMAL LOW   ;BE SURE
;EADCH09:PEAK BODY CURRENT   ;>SET HI    NORMAL LOW
;EADCH10:WINDOW ARC          ;>SET HI    NORMAL LOW
;EADCH11:A                   ;>SET HI    NORMAL LOW
;EADCH12:HIGH REF POWER      ;>SET HI    NORMAL LOW
;EADCH13:VAC-ION CURRENT     ;>SET HI    NORMAL LOW
;EADCH14:NOT.COLD STANDBY    ;>SET HI    NORMAL HI
;EADCH15:HVPS LOW            ;>SET HI    NORMAL LOW














;OUT0
;0 POWER_ON
;1 HV_ENABLE
;2 PULSING_ENABLE
;3 PULSE_TRIG
;4 COOL_SYS_NM
;5 LVPS_RECT_EN
;6 WG_SW_CTLEN
;7 FIL_BIAS_EN

ADBUF0                  EQU 18H
ADBUF1                  EQU 19H
ADBUF2                  EQU 1AH
ADBUF3                  EQU 1BH
ADBUF4                  EQU 1CH
ADBUF5                  EQU 1DH
ADBUF6                  EQU 1EH
ADBUF7                  EQU 1FH



OUT0_ADR                EQU 24H
POWER_ON_OF             REG 24H.0      ;0   DS68 *
HV_ENABLE_OF            REG 24H.1      ;1   DS70      ;HV _ON
PULSING_ENABLED_OF      REG 24H.2      ;2   DS72 *
PULSE_TRIG_OF           REG 24H.3      ;3   DS71 *
COOL_SYS_NM_OF          REG 24H.4      ;4   DS86 *
LVPS_RECT_EN_OF         REG 24H.5      ;5   DS67 *
WG_SW_CTLEN_OF          REG 24H.6      ;6   DS84 *
FIL_BIAS_EN_OF          REG 24H.7      ;7   DS90 *

OUT1_ADR                EQU 25H
LOCAL_CONTROL_OF        REG 25H.0      ;8    DS73 *
KEEP_ALIVE_MODE_OF      REG 25H.1      ;9    DS81 *
FAULT_RESET_OF          REG 25H.2      ;10   DS78 *
CROWBAR_FIRED_OF        REG 25H.3      ;11   DS75 *
BATTLE_SHORT_OF         REG 25H.4      ;12   DS74 *
EX_ION_I_OF             REG 25H.5      ;13   DS85 *
ORS_CLS_OF              REG 25H.6      ;14   DS87 *
HV_READY_OF             REG 25H.7      ;15   DS69 *

OUT2_ADR                EQU 26H
STANDBY_OF              REG 26H.0      ;16 DS80 *
SUB_SYS_NORM_OF         REG 26H.1      ;17 DS89 *
FL_ENABLE_OF            REG 26H.2      ;18 DS77 *    ;a
RAD_ON_OF               REG 26H.3      ;19 DS82 *     ;
FAULT_OF                REG 26H.4      ;20 DS76 *     ;
LOAD_POS_OF             REG 26H.5      ;21 DS83
EXT_INT_CLS_OF          REG 26H.6      ;22 DS88 *
NORMAL_MODE_OF          REG 26H.7      ;23 DS79 *     ;


IN0                     EQU 27H
POWER_ON_IF             REG 27H.0   ;00  ;DS1
POWER_OFF_IF            REG 27H.1   ;01  ;DS2
HV_ON_IF                REG 27H.2   ;02  ;DS3
HV_OFF_IF               REG 27H.3   ;03  ;DS4
PULSING_ON_IF           REG 27H.4   ;04  ;DS5
PULSING_OFF_IF          REG 27H.5   ;05  ;DS6
LOCAL_CTL_IF            REG 27H.6   ;06  ;DS7
BATTLE_SHORT_IF         REG 27H.7   ;07  ;DS11

IN1                     EQU 28H
LL_TF_RST_IF            REG 28H.0   ;08  ;DS12
NORMAL_MODE_IF          REG 28H.1   ;09   <<<FROM REMOTE  ;DS10
STDBY_MODE_IF           REG 28H.2   ;10   <<<FROM REMOTE  ;DS9
KEEP_ALIVE_IF           REG 28H.3   ;11   <<<FROM REMOTE  ;DS8
REMOTE_F_RST_IF         REG 28H.4   ;12   <<<FROM REMOTE  ;DS13
LOAD_ANT_SEL_IF         REG 28H.5   ;13   <<<FROM REMOTE  ;DS14
PULSE_ENABLED_IF        REG 28H.6   ;14   <<<FROM REMOTE  ;DS33
N15A_IF                 REG 28H.7   ;15   <<<-15A ADF1.0
;GRID_DRIVE_PS1_NORM_IF REG 28H.7   ;15   <<< DS21^

IN2                     EQU 29H
GRID_DRIVE_PS2_NORM_IF  REG 29H.0   ;16   ;DS22
P5A_IF                  REG 29H.1   ;17   ;+5A ADF0.0
;BEAM_REG_1_IF           REG 29H.1   ;17   ;DS23^
BEAM_REG_2_IF           REG 29H.2   ;18   ;DS24
P25A_IF                 REG 29H.3   ;19   ;+25A ADF0.7
;SUB_SYSNORM0_IF         REG 29H.3   ;19   ;DS25
P15A_IF                 REG 29H.4   ;20   ;+15A ADF1.6
;SUB_SYSNORM1_IF         REG 29H.4   ;20   ;DS26
WG_SW_L_POS_IF          REG 29H.5   ;21   ;DS29
WG_SW_A_POS_IF          REG 29H.6   ;22   ;DS30
EX_RAD_INTK1_IF         REG 29H.7   ;23   ;DS31


IN3                     EQU 2AH
EX_RAD_INTK2_IF         REG 2AH.0   ;24   ;DS32
CROWBAR_FIRED_IF        REG 2AH.1   ;25   ;DS34
EX_ION_CURR1_IF         REG 2AH.2   ;26   ;DS35^
EX_ION_CURR2_IF         REG 2AH.3   ;27   ;DS36
WG_PRESS_IF             REG 2AH.4   ;28   ;DS39
WATER_TEMP_IF           REG 2AH.5   ;29   ;DS40
AIR_TEMP0_IF            REG 2AH.6   ;30   ;DS41
AIR_TEMP1_IF            REG 2AH.7   ;31   ;DS42

IN4                     EQU 2BH
AIR_TEMP2_IF            REG 2BH.0   ;32   ;DS43
HVPS_IF                 REG 2BH.1   ;33   ;DS44
TWT_1_IF                REG 2BH.2   ;34   ;DS45^
TWT_2_IF                REG 2BH.3   ;35   ;DS46
MW_COMP_IF              REG 2BH.4   ;36   ;DS47
EXTRA1_IF               REG 2BH.5   ;37   ;DS48
EXTRA2_IF               REG 2BH.6   ;38   ;DS49
HVPS_CAB_IF             REG 2BH.7   ;39   ;DS50

IN5                     EQU 2CH
BEAM_BOOSTER_IF         REG 2CH.0   ;40   ;DS51
FPA_CAB_IF              REG 2CH.1   ;41   ;DS52
TWT1_IF                 REG 2CH.2   ;42   ;DS53
TWT2_IF                 REG 2CH.3   ;43   ;DS54
EXTRA_IF                REG 2CH.4   ;44   ;DS55
DOOR1_IF                REG 2CH.5   ;45   ;DS56
DOOR2_IF                REG 2CH.6   ;46   ;DS57
DOOR3_IF                REG 2CH.7   ;47   ;DS58

IN6                     EQU 2DH
DOOR4_IF                REG 2DH.0   ;48   ;DS59
ION_1_NORM_IF           REG 2DH.1   ;49   ;DS60^
ION_2_NORM_IF           REG 2DH.2   ;50   ;DS61
CROWBAR_RDY_IF          REG 2DH.3   ;51   ;DS64
SOL1_CURR_NORM_IF       REG 2DH.4   ;52   ;DS65^
SOL2_CURR_NORM_IF       REG 2DH.5   ;53   ;DS66
EMER_OFF_IF             REG 2DH.6   ;<<<<<<<<<
FAULT_SIGNAL_IF         REG 2DH.7   ;<<<<<<<<<

IN7                     EQU 2EH
FL_HV_INHIB_EF          REG 2EH.0   ;54    ;DS15
FL_PS_INHIB_EF          REG 2EH.1   ;55    ;DS16
FL_HV_LOW_EF            REG 2EH.2   ;56    ;DS37
FL_HV_HIGH_EF           REG 2EH.3   ;57    ;DS38
TWT1_FB_ON_EF           REG 2EH.4   ;58    ;DS62^
TWT2_FB_ON_EF           REG 2EH.5   ;59    ;DS63
P15V_PS_NORM_EF         REG 2EH.6   ;60    ;DS20
N15V_PS_NORM_EF         REG 2EH.7   ;61    ;DS18

IN8                     EQU 2FH
P5V_PS_NORM_EF          REG 2FH.0   ;62    ;DS17
P25V_PS_NORM_EF         REG 2FH.1   ;63    ;DS19
RADIATION_EF            REG 2FH.2   ;64    ;DS27
FAULT_EF                REG 2FH.3   ;65    ;DS28
;WT1_FB_ON_EF           REG 2FH.4
;WT2_FB_ON_EF           REG 2FH.5
;15V_PS_NORM_EF         REG 2FH.6
;15V_PS_NORM_EF         REG 2FH.7










F1                      REG 20H.0
F2                      REG 20H.1
F3                      REG 20H.2
F4                      REG 20H.3
F5                      REG 20H.4
SMOD_F                  REG 20H.5
BS_CF                   REG 20H.6
E_CF                    REG 20H.7

FL_HV_INHIB_PF          REG 21H.0
RMTRST_F                REG 21H.1
TIMEOUT_CF              REG 21H.2
A_CF                    REG 21H.3
EX_ION_I_CF             REG 21H.4
CVABLE_CF               REG 21H.5
RST_CF                  REG 21H.6
START_UP_OF             REG 21H.7

ABLE_CF                 REG 22H.0
PSP5ISO_IF              REG 22H.1
FAC_F		        REG 22H.2
FL_HV_INHIB_CF          REG 22H.3
BIAS_ON_CF              REG 22H.4
HV_RDY_IF               REG 22H.5
CVP5_IF                 REG 22H.6
BUF_F                   REG 22H.7

TX232_F                 REG 23H.0
RMT_POWERON_IF          REG 23H.1
RMT_BATTLE_IF           REG 23H.2
CB_TRIG_F0              REG 23H.3
CB_TRIG_F1              REG 23H.4
FL_HV_LOW_BF            REG 23H.5
;HVT_F                  REG 23H.6
TUBE2_F                 REG 23H.7


;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LED             REG P1.0
EESWP           REG P1.1
EESCL           REG P1.2
EESDA           REG P1.3
JA1             REG P1.4
JA2             REG P1.5
JA3             REG P1.6      ;TO JA4
POWDN           REG P1.7


RX232_P         REG P3.0 ;RXD             ;10
TX232_P         REG P3.1 ;TXD  ; <------  ;11
ADACS           REG P3.2 ;INT0            ;12
JA4             REG P3.3 ;INT1            ;13
ADCE            REG P3.4 ;T0   ;<-------  ;14
ADBCS           REG P3.5 ;T1              ;15
;CL             REG P3.6 ;WR              ;16
;DA             REG P3.7 ;RD              ;17





;FLAGA           EQU 20H
;F1              REG 20H.0
;FIRST_F         REG 20H.1
;F2              REG 20H.2
;POWERON_F       REG 20H.3
;BUF_F           REG 20H.4
;POWEROFF_F      REG 20H.5
;PROC_F          REG 20H.6
;PUSH_F          REG 20H.7

;FLAGB           EQU 21H
;SAMPOVER_F      REG 21H.0
;PROC1_F         REG 21H.1
;2              REG 21H.2
;OWERON_F       REG 21H.3
;UF_F           REG 21H.4
;OWEROFF_F      REG 21H.5
;ROC_F          REG 21H.6
;ROC_F          REG 21H.7

;FLAGB           EQU 21H
;BUF0            EQU 22H
;BUF1            EQU 23H
;BUF2            EQU 24H
;BUF3            EQU 25H
;LPCI            EQU 26H
;DPLB            EQU 27H
;DPHB            EQU 28H
;KEYF            EQU 29H



INDEX30         EQU 08H
INDEX31         EQU 09H
INDEX32         EQU 0AH
INDEX20         EQU 0BH
INDEX21         EQU 0CH
INDEX22         EQU 0DH
INDEX10         EQU 0EH
INDEX11         EQU 0FH

TXDATA_BIT      EQU 10H
TXDATA_BYTE     EQU 11H
TXDATA_CHK      EQU 12H
TXDATA_BUF      EQU 13H
RXDATA_BIT      EQU 14H
RXDATA_TIM      EQU 15H
RXDATA_BUF      EQU 16H
PUSHIN_BUF      EQU 17H


;BUF            EQU 08H
RXB3            EQU 09H
FLAGX           EQU 0AH
RXB_CNT         EQU 0BH
RXB0            EQU 0CH
RXB1            EQU 0DH
RXB2            EQU 0EH
PUSHIN_CNT      EQU 0FH

FLAGA           EQU 20H
FLAGB           EQU 21H
;UF0            EQU 22H
;UF1            EQU 23H
;UF2            EQU 24H
;UF3            EQU 25H
;PCI            EQU 26H
;PLB            EQU 27H
;PHB            EQU 28H
;EYF            EQU 29H
;INDEX10        EQU 2AH
;INDEX11        EQU 2BH
;INDEX12        EQU 2CH
;INDEX30        EQU 2DH
;INDEX31        EQU 2EH
;INDEX32        EQU 2FH

TEST_FLAG0      EQU 30H
TEST_FLAG1      EQU 31H
TIMER0L         EQU 32H
TIMER0H         EQU 33H
TIMER1L         EQU 34H    ;<<<<<<<  TIMER
TIMER1H         EQU 35H    ;<<<<<<<  TIMER
TIMER2L         EQU 36H
TIMER2H         EQU 37H
TIMER3L         EQU 38H
TIMER3H         EQU 39H
TIMER4L         EQU 3AH
TIMER4H         EQU 3BH

CHKSUM0         EQU 3CH
CHKSUM1         EQU 3DH
EEADR0          EQU 3EH
EEADR1          EQU 3FH


TX232_MOD       EQU 40H
TX232_CNT       EQU 41H
TX232_MOD2      EQU 42H
AD_CNT          EQU 43H
TIME_BASE       EQU 44H
TFLAG           EQU 45H
ADFLAG0         EQU 46H
ADFLAG1         EQU 47H
ADFLAG2         EQU 48H
ADFLAG3         EQU 49H
CB_TRIG_CNT     EQU 4AH
ERROUT0         EQU 4BH
ERROUT1         EQU 4CH
RXTIME0         EQU 4DH
RXTIME1         EQU 4EH
AIR_TEMP0_TIM   EQU 4FH


TESTOUT0        EQU 50H
TESTOUT1        EQU 51H
TESTOUT2        EQU 52H
TESTOUT3        EQU 53H
TESTOUT4        EQU 54H
TESTOUT5        EQU 55H
TESTOUT6        EQU 56H
TESTOUT7        EQU 57H
TESTOUT8        EQU 58H
TESTOUT9        EQU 59H
TESTOUT10       EQU 5AH
TESTOUT11       EQU 5BH
TESTOUT12       EQU 5CH
XC0             EQU 5DH
XC1             EQU 5EH










ERRLATCH2       EQU 50H
ERRLATCH3       EQU 51H
ERRLATCH0       EQU 52H
ERRLATCH1       EQU 53H
IN0_BUF         EQU 54H
IN0_CNT         EQU 55H
IN0_B           EQU 56H
IN1_B           EQU 57H
IN2_B           EQU 58H
IN3_B           EQU 59H
IN4_B           EQU 5AH
IN5_B           EQU 5BH
IN6_B           EQU 5CH
IN7_B           EQU 5DH
IN7_BB          EQU 5EH
CHANG_CNT       EQU 5FH
NORMAL_CNT      EQU 60H
TXDATA_MOD      EQU 61H
TXDATA_MODB     EQU 62H
PUSHIN_CNT0     EQU 63H
FL_HV_LOW_CNT   EQU 64H
PULSE_ENABLE_CNT EQU 65H
PUSH_STACK_K    EQU 66H




        .SYMBOLS
        ORG 00H
        JMP START
        ORG 0BH
        JMP TIME0_PRG
        ORG 13H
        JMP INT1_PRG
        NOP
        NOP
        NOP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIME0_PRG:                              ;;
        PUSH ACC                        ;;
        PUSH PSW                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV TL0,#<TIME0_K               ;;3
        MOV TH0,#>TIME0_K               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC RXB_CNT                     ;;
        MOV A,RXB_CNT                   ;;
        CLR C                           ;;
        SUBB A,#30                      ;;
        JC $+5                          ;;
        MOV RXB0,#0                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC RXDATA_TIM                  ;;
        MOV A,RXDATA_TIM                ;;
        CLR C                           ;;
        SUBB A,#2                       ;;
        JC $+5                          ;;
        MOV RXDATA_BIT,#0               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC TIME_BASE                   ;;
        MOV A,TIME_BASE                 ;;
        CLR C                           ;;
        SUBB A,#TIME_BASE_K             ;;
        JC TIME0_END                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC NORMAL_CNT                  ;;
        MOV A,NORMAL_CNT                ;;
        JNZ $+4                         ;;
        DEC NORMAL_CNT                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC PULSE_ENABLE_CNT            ;;<<ADD 2005,07,14
        MOV A,PULSE_ENABLE_CNT          ;;<<
        JNZ $+4                         ;;<<
        DEC PULSE_ENABLE_CNT            ;;<<
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC AIR_TEMP0_TIM	  		    ;;<<20180412  333MS
        MOV A,AIR_TEMP0_TIM				;;<<20180412
        JNZ $+4                         ;;<<20180412
        DEC AIR_TEMP0_TIM               ;;<<20180412
		CPL LED							;;<<20180412	
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV TIME_BASE,#0                ;;
        MOV TFLAG,#00011111B            ;;
TIME0_END:                              ;;
        POP PSW                         ;;
        POP ACC                         ;;
        RETI                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INT1_PRG:                               ;;
        PUSH ACC                        ;;
        PUSH PSW                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV RXDATA_TIM,#0               ;;
        MOV A,PUSHIN_BUF                ;;
        JZ $+5                          ;;
        LJMP INT1_END                   ;;
        MOV A,RXDATA_BIT                ;;
        CALL BIT_TRANS                  ;;
        JB JA2,INT1_PRG1                ;;
INT1_PRG0:                              ;;
        CPL A                           ;;
        ANL A,RXDATA_BUF                ;;
        MOV RXDATA_BUF,A                ;;
        JMP INT1_PRG2                   ;;
INT1_PRG1:                              ;;
        ORL A,RXDATA_BUF                ;;
        MOV RXDATA_BUF,A                ;;
INT1_PRG2:                              ;;
        INC RXDATA_BIT                  ;;
        MOV A,#8                        ;;
        XRL A,RXDATA_BIT                ;;
        JZ $+5
        LJMP INT1_END                   ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB0                      ;;
        JNZ INT1_PRG3                   ;;
        MOV A,RXDATA_BUF                ;;
        CJNE A,#1AH,$+5                 ;;
        MOV RXB0,A                      ;;
        CJNE A,#2BH,$+5                 ;;
        MOV RXB0,A                      ;;
        CJNE A,#3CH,$+5                 ;;
        MOV RXB0,A                      ;;
        MOV RXB_CNT,#0                  ;;
        JMP INT1_END                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INT1_PRG3:                              ;;
        MOV A,RXB0                      ;;
        CJNE A,#1AH,INT1_PRG4           ;;
        MOV RXB1,RXDATA_BUF             ;;
        MOV RXB0,#1BH                   ;;
        MOV RXB_CNT,#0                  ;;
        JMP INT1_END                    ;;
INT1_PRG4:                              ;;
        CJNE A,#1BH,INT1_PRG5           ;;
        MOV RXB2,RXDATA_BUF             ;;
        MOV RXB0,#1CH                   ;;
        MOV RXB_CNT,#0                  ;;
        JMP INT1_END                    ;;
INT1_PRG5:                              ;;
        CJNE A,#1CH,INT1_PRG6           ;;
        MOV RXB3,RXDATA_BUF             ;;
        MOV RXB0,#0H                    ;;
        MOV A,#00000001B                ;;
        ORL FLAGX,A                     ;;
        JMP INT1_END                    ;;
INT1_PRG6:                              ;;
        CJNE A,#2BH,INT1_PRG7           ;;
        MOV A,RXDATA_BUF                ;;
        CJNE A,#38H,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#49H,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#5AH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#6BH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#7CH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#8DH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#9EH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#8EH,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#27H,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        CJNE A,#13H,$+5                 ;;
        MOV PUSHIN_BUF,A                ;;
        MOV PUSHIN_CNT,#0               ;;
        MOV RXB0,#0                     ;;
        JMP INT1_END                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INT1_PRG7:                              ;;
        CJNE A,#3CH,INT1_END            ;;
        MOV A,RXDATA_BUF                ;;
        CLR C                           ;;
        SUBB A,#8                       ;;
        JNC INT1_END                    ;;
        MOV TXDATA_MODB,RXDATA_BUF      ;;
        MOV PUSHIN_CNT,#0               ;;
        MOV RXB0,#0                     ;;
        JMP INT1_END                    ;;


INT1_END:                               ;;
        POP PSW                         ;;
        POP ACC                         ;;
        RETI                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



START_FAC:
        MOV DPTR,#OUT0_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV DPTR,#OUT1_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV DPTR,#OUT2_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV DPTR,#OUT3_ADDR
        MOV A,#255
        MOVX @DPTR,A
	JMP START_FACIN


START:
        CALL NOPPQ
        CALL NOPP5
        CALL NOPP8
        CALL NOPP7
 DB 43H,8EH,03H
        MOV DPTR,#OUT0_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV DPTR,#OUT1_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV DPTR,#OUT2_ADDR
        MOV A,#255
        MOVX @DPTR,A
LLKK:
        MOV DPTR,#OUT3_ADDR
        MOV A,#255
        MOVX @DPTR,A
        MOV SP,#PUSH_STACK_K
	CLR FAC_F		;;


        MOV IE,#00000110B
        MOV IP,#00000100B
        MOV TCON,#00000100B

        CALL INIT_RS232
        SETB TI


        MOV FLAGX,#0
START_FACIN:
        MOV TX232_MOD,#0
        MOV TX232_MOD2,#0
        MOV TX232_CNT,#255
        MOV AD_CNT,#255
        MOV CB_TRIG_CNT,#0
        CLR CB_TRIG_F0
        CLR CB_TRIG_F1
        MOV ERROUT0,#11000000B
        MOV ERROUT1,#00001111B
;       SETB P5V_F
        SETB CVP5_IF
        SETB PSP5ISO_IF
        CLR FL_HV_INHIB_CF
        CLR JA1
        CALL DLY01S
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#KEY_ADDR
        MOVX A,@DPTR
        CLR TUBE2_F
        JB ACC.0,$+5		
        SETB TUBE2_F
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

        CALL LOAD_SET
        MOV TIMER0L,#0
        MOV TIMER0H,#0
        MOV TIMER1L,#0
        MOV TIMER1H,#0
        MOV TIMER2L,#0
        MOV TIMER2H,#0
        MOV TIMER3L,#0
        MOV TIMER3H,#0
        MOV TIMER4L,#0
        MOV TIMER4H,#0
        MOV ERRLATCH0,#0
        MOV ERRLATCH1,#0
        MOV ERRLATCH2,#0
        MOV ERRLATCH3,#0
        MOV TXDATA_BIT,#250
        MOV TXDATA_BYTE,#250
        MOV TXDATA_MOD,#0
        MOV TXDATA_MODB,#0
        MOV RXDATA_BIT,#0
        MOV RXDATA_TIM,#0
        MOV PUSHIN_BUF,#0

        SETB LVPS_RECT_EN_OF          ;;
        SETB EA
        SETB TR0
        CALL LOAD_INPUT
        CALL LOAD_INPUT
        CALL LOAD_INPUT
        CALL LOAD_INPUT
        CALL LOAD_INPUT
        CALL LOAD_INPUT
        MOV R7,#32
START1:
        CALL LOAD_ADA
        CALL LOAD_ADF
        CALL LOAD_AD_STATUS
        DJNZ R7,START1
        CALL CHK_AD

        SETB FL_HV_INHIB_PF
        JB FL_HV_INHIB_EF,$+5
        CLR FL_HV_INHIB_PF

        MOV C,EX_ION_CURR1_IF               ;;
        ORL C,EX_ION_CURR2_IF               ;;
        CPL C                               ;;
        CLR EX_ION_I_CF                     ;;
        JNC $+4                             ;;
        SETB EX_ION_I_CF                    ;;
                                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:                                       ;;
;        INC LED_CNT                         ;;
;        MOV A,LED_CNT                       ;;
;        MOV C,ACC.7                         ;;
;       MOV LED,C                           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL CHKSAVE                        ;;
        JNB FAC_F,$+6                       ;;
        LJMP FACPRG   	                    ;;
        CALL TXDATA                         ;;
        CLR  SMOD_F                         ;;
        CALL LOAD_ADA                       ;;
        SETB JA1                            ;;
        CALL LOAD_ADF                       ;;
        CALL LOAD_AD_STATUS                 ;;
        CALL CHK_AD                         ;;
        CALL LOAD_INPUT                     ;;
        CALL SPEED_RST                      ;;
        CALL PROCESS                        ;;
        CALL OUTPRG                         ;;
        CALL LOAD_TESTF                     ;;
        CALL RX232_PRG                      ;;
        JNB BUF_F,$+6                       ;;
        LJMP TEST_PRG                       ;;
        CALL TX232                          ;;
        CALL TX232MOD_PRG                   ;;
        JMP MAIN                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232MOD_PRG:                               ;;
        JNB TX232_F,$+4                     ;;
        RET                                 ;;
        MOV TX232_MOD,TX232_MOD2            ;;
        RET                                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

NOPP9:
        NOP
        RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MASK_PRG:                                   ;;
        MOVX A,@DPTR                        ;;
        MOV R0,A                            ;;
        INC DPTR                            ;;
        MOVX A,@DPTR                        ;;
        MOV R1,A                            ;;
                                            ;;
                                            ;;
        MOV A,R1                            ;;
        ANL A,R0                            ;;
        MOV R2,A                            ;;NORMAL   11
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R0                            ;;
        ORL A,R1                            ;;
        CPL A                               ;;
        MOV R3,A                            ;;XOR     00
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R2                            ;;
        CPL A                               ;;
        ANL A,R0                            ;;
        MOV R0,A                            ;;OFF     01
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R2                            ;;ON      10
        CPL A                               ;;
        ANL A,R1                            ;;
        CPL A                               ;;
        MOV R1,A                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R1                            ;;
        CPL A                               ;;
        ORL A,R3                            ;;
        ORL A,R0                            ;;
        RET                                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
OUTPRG:                                     ;;
        MOV C,POWER_ON_OF          ;1       ;;
        MOV A.0,C                           ;;
        MOV C,HV_ENABLE_OF         ;2       ;;
        MOV A.1,C                           ;;
        MOV C,PULSING_ENABLED_OF   ;3       ;;
        MOV A.2,C                           ;;
        MOV C,PULSE_TRIG_OF        ;4       ;;
        MOV A.3,C                           ;;
        MOV C,COOL_SYS_NM_OF       ;7       ;;
        MOV A.4,C                           ;;
        MOV C,LVPS_RECT_EN_OF      ;11      ;;
        MOV A.5,C                           ;;
        MOV C,WG_SW_CTLEN_OF       ;12      ;;
        MOV A.6,C                           ;;
        MOV C,FIL_BIAS_EN_OF       ;13      ;;
        MOV A.7,C                           ;;
        MOV DPTR,#OUT0_ADDR                 ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,KEEP_ALIVE_MODE_OF   ;9       ;;
        MOV A.0,C                           ;;
        MOV C,STANDBY_OF                    ;;
        MOV A.1,C                           ;;
        MOV C,LOCAL_CONTROL_OF              ;;
        MOV A.2,C                           ;; %
        MOV C,ORS_CLS_OF                    ;;
        CPL C                               ;;
        MOV A.3,C                           ;;
        MOV DPTR,#OUT1_ADDR                 ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,TWT1_FB_ON_EF        ;11      ;;BSC A B3  DS62
        CPL C                               ;;
        MOV A.0,C                           ;;
        MOV C,EX_ION_I_OF          ;12      ;;BSC B B4  DS85
        CPL C                               ;;
        MOV A.1,C                           ;;
        MOV C,ION_2_NORM_IF        ;13      ;;BSC C B5  DS61
        MOV A.2,C                           ;;
        MOV C,SOL2_CURR_NORM_IF    ;7       ;; B06   DS66
        MOV A.3,C                           ;;
        MOV C,TWT2_FB_ON_EF        ;4       ;; B07   DS63
        CPL C                               ;;
        MOV A.4,C                           ;;
        MOV C,BEAM_REG_2_IF        ;3       ;; B08   DS24
        MOV A.5,C                           ;;
        MOV C,CROWBAR_RDY_IF       ;2       ;; B09   DS64
        MOV A.6,C                           ;;
        MOV C,ION_1_NORM_IF        ;1       ;; B10   DS60
        MOV A.7,C                           ;;
        MOV DPTR,#OUT2_ADDR                 ;;
        XRL A,#11111111B                    ;;
        MOVX @DPTR,A                        ;; TO BSC
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR A                               ;;
        MOV C,SOL1_CURR_NORM_IF             ;;  B11  DS65
        MOV A.0,C                           ;;
        MOV C,ORS_CLS_OF                    ;;  B12  DS87
        MOV A.1,C                           ;;
        MOV C,COOL_SYS_NM_OF                ;;  B13  DS86
        MOV A.2,C                           ;;
        MOV C,AIR_TEMP1_IF                  ;;  B14  DS42 OR DS43
        ORL C,AIR_TEMP2_IF                  ;;
        MOV A.3,C                           ;;
        MOV C,AIR_TEMP0_IF                  ;;  B15  DS41 OR DS51
        ORL C,BEAM_BOOSTER_IF               ;;
        MOV A.4,C                           ;;
        XRL A,#00011111B                    ;;
        MOV DPTR,#OUT3_ADDR                 ;;
        MOVX @DPTR,A                        ;; TO BSC
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR A                               ;;
        MOV C,FAULT_OF                      ;;
        MOV A.3,C                           ;;
        SETB C                              ;;
        MOV A.5,C                           ;;D0
        CLR C                               ;;
        MOV A.6,C                           ;;D1
        CLR C                               ;;
        MOV A.7,C                           ;;D2
        XRL A,#11100000B                    ;;
        MOV DPTR,#OUT4_ADDR                 ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,STANDBY_OF           ;1       ;;
        MOV A.0,C                           ;;
        MOV C,NORMAL_MODE_OF       ;2       ;;
        MOV A.1,C                           ;;
        MOV C,KEEP_ALIVE_MODE_OF   ;3       ;;
        MOV A.2,C                           ;;
        MOV C,CROWBAR_FIRED_OF     ;4       ;;
        MOV A.3,C                           ;;
        MOV C,RAD_ON_OF            ;7       ;;
        MOV A.4,C                           ;;
        MOV C,BATTLE_SHORT_OF      ;11      ;;
        MOV A.5,C                           ;;
        MOV C,LOAD_POS_OF          ;12      ;;
        MOV A.6,C                           ;;
        MOV C,LOCAL_CONTROL_OF     ;13      ;;a
        MOV A.7,C                           ;;
        MOV DPTR,#OUT5_ADDR                 ;;
        MOVX @DPTR,A                        ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,POWER_ON_OF          ;1  LAMP ;;
        MOV A.0,C                           ;;
        MOV C,HV_READY_OF          ;18 LAMP ;;
        MOV A.1,C                           ;;
        MOV C,HV_ENABLE_OF         ;15 LAMP ;;
        MOV A.2,C                           ;;
        MOV C,PULSING_ENABLED_OF   ;16 LAMP ;;
        MOV A.3,C                           ;;
        MOV C,PULSE_TRIG_OF        ;17 LAMP ;;
        MOV A.4,C                           ;;
        MOV C,FAULT_OF             ;9  LAMP ;;
        MOV A.5,C                           ;;
        MOV C,CROWBAR_FIRED_OF     ;23 LAMP ;;
        MOV A.6,C                           ;;
        MOV C,EX_ION_I_OF          ;19 LAMP ;;
        MOV A.7,C                           ;;
        MOV DPTR,#LOUT0_ADDR                ;;
        XRL A,#255                          ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,RAD_ON_OF            ;10 LAMP ;;
        MOV A.0,C                           ;;
        MOV C,LOAD_POS_OF          ;8       ;;
        MOV A.1,C                           ;;
        MOV C,ORS_CLS_OF           ;20 LAMP ;;
        MOV A.2,C                           ;;
        MOV C,EXT_INT_CLS_OF       ;22 LAMP ;;
        MOV A.3,C                           ;;
        MOV C,SUB_SYS_NORM_OF      ;21 LAMP ;;
        MOV A.4,C                           ;;
        MOV C,COOL_SYS_NM_OF       ;7  LAMP ;;
        MOV A.5,C                           ;;
        MOV C,FIL_BIAS_EN_OF       ;13 TIMER;;
        MOV A.6,C                           ;;
        MOV C,HV_ENABLE_OF         ;2  TIMER;;
        MOV A.7,C                           ;;
        MOV DPTR,#LOUT1_ADDR                ;;
        XRL A,#11111111B                    ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR A                               ;;
        MOV C,BATTLE_SHORT_OF      ;5  LAMP ;;
        MOV A.0,C                           ;;
        MOV C,LOCAL_CONTROL_OF     ;6  LAMP ;;
        MOV A.1,C                           ;;
        MOV DPTR,#LOUT2_ADDR                ;;
        XRL A,#00000011B                    ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,ERRLATCH0                     ;;
        MOV C,B.1                           ;;AS2
        MOV A.0,C                           ;;C4JP2-01 OUT24
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.3                           ;;AS4
        MOV F0,C
        CLR C
        MOV A.1,C                           ;;C4JP2-02 OUT25
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.2                           ;;AS3
        MOV A.2,C                           ;;C4JP2-03 OUT26
        MOV C,B.4                           ;;AS5
        MOV A.3,C                           ;;C4JP2-04 OUT27
        MOV C,B.5                           ;;AS6
        MOV A.4,C                           ;;C4JP2-05 OUT28
        MOV C,B.6                           ;;AS7
        MOV A.5,C                           ;;C4JP2-06 OUT29
        MOV B,ERRLATCH1                     ;;
        MOV C,B.7                           ;;AS16
        MOV A.6,C                           ;;C4JP2-07 OUT30
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;       MOV C,B.1                           ;;AS10
        MOV C,F0
        MOV A.7,C                           ;;C4JP2-08 OUT31
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LOUT3_ADDR                ;;
        XRL A,#00000000B                    ;;
        MOVX @DPTR,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.2                           ;;AS11
        MOV A.0,C                           ;;C4JP2-09 OUT32
        MOV C,B.3                           ;;AS12
        MOV A.1,C                           ;;C4JP2-10 OUT33
        MOV C,B.4                           ;;AS13
        MOV A.2,C                           ;;C4JP2-11 OUT34
        MOV C,B.5                           ;;AS14
        MOV A.3,C                           ;;C4JP2-12 OUT35
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,ERRLATCH2                     ;;
        MOV C,B.1                           ;;BS2
        MOV A.4,C                           ;;C4JP2-13 OUT36
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.3                           ;;BS4
        MOV F0,C
        CLR C
        MOV A.5,C                           ;;C4JP2-14 OUT37
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.2                           ;;BS3
        MOV A.6,C                           ;;C4JP2-15 OUT38
        MOV C,B.4                           ;;BS5
        MOV A.7,C                           ;;C4JP2-16 OUT39
        MOV DPTR,#LOUT4_ADDR                ;;
        XRL A,#00000000B                    ;;
        MOVX @DPTR,A                        ;;
        MOV C,B.5                           ;;BS6
        MOV A.0,C                           ;;C4JP2-17 OUT40
        MOV C,B.6                           ;;BS7
        MOV A.1,C                           ;;C4JP2-18 OUT41
        MOV B,ERRLATCH3                     ;;
        MOV C,B.7                           ;;BS16
        MOV A.2,C                           ;;C4JP2-19 OUT42
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;       MOV C,B.1                           ;;BS10
        MOV C,F0                            ;;
        MOV A.3,C                           ;;C4JP2-20 OUT43
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.2                           ;;BS11
        MOV A.4,C                           ;;C4JP2-21 OUT44
        MOV C,B.3                           ;;BS12
        MOV A.5,C                           ;;C4JP2-22 OUT45
        MOV C,B.4                           ;;BS13
        MOV A.6,C                           ;;C4JP2-23 OUT46
        MOV C,B.5                           ;;BS14
        MOV A.7,C                           ;;C4JP2-24 OUT47
        MOV DPTR,#LOUT5_ADDR                ;;
        XRL A,#00000000B                    ;;
        MOVX @DPTR,A                        ;;
        RET                                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



NOPP8:
        NOP
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FAC_COM:			;;
        MOV A,RXB2              ;;
        XRL A,#0CAH             ;;
        JNZ $+5                 ;;
        LJMP FAC_SET            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2              ;;
        XRL A,#0CBH             ;;
        JNZ $+5                 ;;
        LJMP FAC_CLR            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2              ;;
        XRL A,#0CCH             ;;
        JNZ $+5                 ;;
        LJMP FAC_OUT_WALL       ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2              ;;
	ANL A,#0F0H		;;
        XRL A,#0D0H             ;;
        JNZ $+5                 ;;
        LJMP FAC_OUT_WBYTE      ;;
	RET			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;	
FAC_SET:			;;
	SETB FAC_F		;;
	RET			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;	
FAC_CLR:			;;
	CLR FAC_F		;;
	RET			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FAC_OUT_WBYTE:			;;
        JB FAC_F,$+4		;;
	RET			;;
	MOV A,RXB2		;;
	ANL A,#0FH		;;
        ADD A,#TESTOUT0 	;;
        MOV R0,A	        ;;
	MOV A,RXB3		;;
	MOV @R0,A		;;
	RET			;;	
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
FAC_OUT_WALL:			;;
        JB FAC_F,$+4		;;
	RET			;;
	MOV A,RXB3		;;
	MOV TESTOUT0,A		;;
	MOV TESTOUT1,A		;;
	MOV TESTOUT2,A		;;
	MOV TESTOUT3,A		;;
	MOV TESTOUT4,A		;;
	MOV TESTOUT5,A		;;
	MOV TESTOUT6,A		;;
	MOV TESTOUT7,A		;;
	MOV TESTOUT8,A		;;
	MOV TESTOUT9,A		;;
	MOV TESTOUT10,A		;;
	MOV TESTOUT11,A		;;
	MOV TESTOUT12,A		;;
	RET			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;







;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKSAVE:                        ;;
        MOV A,FLAGX             ;;
        ANL A,#00000001B        ;;
        JNZ $+3                 ;;
        RET                     ;;
        ANL FLAGX,#11111110B    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB1              ;;
        XRL A,#0ABH             ;;
        JNZ $+5                 ;;
        LJMP MASK_SAVE          ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB1              ;;
        XRL A,#0CDH             ;;
        JNZ $+5                 ;;
        LJMP FAC_COM            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB1              ;;
        CLR C                   ;;
        SUBB A,#40              ;;
        JNC CHKSAVE1            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB1              ;;
        MOV B,#2                ;;
        MUL AB                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        PUSH A                  ;;
        MOV DPTR,#ADSET_ADDR    ;;
        CALL ADDDPTR            ;;
        MOV A,RXB2              ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB3              ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<SET_EADR   ;;
        MOV EEADR1,#>SET_EADR   ;;
        POP A                   ;;
        ADD A,EEADR0            ;;
        MOV EEADR0,A            ;;
        CLR A                   ;;
        ADDC A,EEADR1           ;;
        MOV EEADR1,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2              ;;
        CALL WBYTE              ;;
        MOV A,RXB3              ;;
        CALL WBYTE              ;;
        MOV TXDATA_MODB,#5	;;
        MOV A,RXB1		;;
        CLR C			;;
        SUBB A,#16		;;
        JC $+5			;;
        MOV TXDATA_MODB,#6	;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKSAVE1:                       ;;
        MOV A,RXB1              ;;
        MOV B,#2                ;;
        MUL AB                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        PUSH A                  ;;
        MOV DPTR,#ADSET_ADDR    ;;
        CALL ADDDPTR            ;;
        MOV A,RXB2              ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB3              ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<SET_EADR   ;;
        MOV EEADR1,#>SET_EADR   ;;
        POP A                   ;;
        ADD A,EEADR0            ;;
        MOV EEADR0,A            ;;
        CLR A                   ;;
        ADDC A,EEADR1           ;;
        MOV EEADR1,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2              ;;
        CALL WBYTE              ;;
        MOV A,RXB3              ;;
        CALL WBYTE              ;;
        MOV TXDATA_MODB,#7
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MASK_SAVE:                              ;;
        MOV R2,#0                       ;;
        MOV R3,#0                       ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,RXB2                      ;;
        MOV B,#8                        ;;
        DIV AB                          ;;
        MOV R0,A                        ;;
        MOV R1,B                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<SET_EADR+120       ;;
        MOV EEADR1,#>SET_EADR+120       ;;
        MOV A,R0                        ;;
        RL A                            ;;
        ADD A,EEADR0                    ;;
        MOV EEADR0,A                    ;;
        CLR A                           ;;
        ADDC A,EEADR1                   ;;
        MOV EEADR1,A                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,RXB3                      ;;
        MOV A,R1                        ;;
        CALL BIT_TRANS                  ;;
        MOV R4,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R4                        ;;
        JNB B.0,$+4                     ;;
        MOV R2,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R4                        ;;
        JNB B.1,$+4                     ;;
        MOV R3,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R4                        ;;
        CPL A                           ;;
        MOV R4,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R0                        ;;
        RL A                            ;;
        MOV DPTR,#MASK_ADDR             ;;
        CALL ADDDPTR                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOVX A,@DPTR                    ;;
        ANL A,R4                        ;;
        ORL A,R2                        ;;
        MOVX @DPTR,A                    ;;
        INC DPTR                        ;;
        MOV R0,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOVX A,@DPTR                    ;;
        ANL A,R4                        ;;
        ORL A,R3                        ;;
        MOVX @DPTR,A                    ;;
        INC DPTR                        ;;
        MOV R1,A                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R0                        ;;
        CALL WBYTE                      ;;
        MOV A,R1                        ;;
        CALL WBYTE                      ;;
        MOV TX232_MOD2,#3               ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;













;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_SET:                       ;;
        MOV EEADR0,#<SET_EADR   ;;
        MOV EEADR1,#>SET_EADR   ;;
        MOV DPTR,#ADSET_ADDR    ;;
        MOV R7,#160             ;;
LOAD_SET1:                      ;;
        CALL RBYTE              ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        DJNZ R7,LOAD_SET1       ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
SAVE_SET:                       ;;
        MOV EEADR0,#<SET_EADR   ;;
        MOV EEADR1,#>SET_EADR   ;;
        MOV DPTR,#ADSET_ADDR    ;;
        MOV R7,#160             ;;
SAVE_SET0:                      ;;
        CALL RBYTE              ;;
        MOV R0,A                ;;
        MOVX A,@DPTR            ;;
        MOV B,A                 ;;
        INC DPTR                ;;
        XRL A,R0                ;;
        JNZ SAVE_SET2           ;;
        DJNZ R7,SAVE_SET0       ;;
        RET                     ;;
SAVE_SET2:                      ;;
        MOV A,EEADR0            ;;
        CLR C                   ;;
        SUBB A,#1               ;;
        MOV EEADR0,A            ;;
        MOV A,EEADR1            ;;
        SUBB A,#0               ;;
        MOV EEADR1,A            ;;
        MOV A,B                 ;;
        CALL WBYTE              ;;
        DJNZ R7,SAVE_SET0       ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

LOAD_TESTF:
        MOV A,TEST_FLAG0
        MOV C,FL_HV_INHIB_CF
        MOV ACC.0,C
        MOV C,TIMEOUT_CF
        MOV ACC.1,C
        MOV C,TUBE2_F
        MOV ACC.2,C
        MOV TEST_FLAG0,A
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_ADF:                       ;;
        MOV A,AD_CNT            ;;
        RL A                    ;;
        MOV DPTR,#ADSET_ADDR    ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV R2,A                ;;
        INC DPTR                ;;
        MOVX A,@DPTR            ;;
        MOV R3,A                ;;
        MOV A,AD_CNT            ;;
        RL A                    ;;
        MOV DPTR,#ADIN_ADDR     ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV R4,A                ;;
        INC DPTR                ;;
        MOVX A,@DPTR            ;;
        MOV R5,A                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R4                ;;
        CLR C                   ;;
        SUBB A,R2               ;;
        MOV A,R5                ;;
        SUBB A,R3               ;;
        MOV F0,C                ;;
        MOV A,AD_CNT            ;;
        JB TUBE2_F,$+6          ;;
        LCALL OPDIR_TBL         ;;
        JNB TUBE2_F,$+6         ;;
        LCALL OPDIR2_TBL         ;;
        JZ $+4                  ;;
        CPL F0                  ;;
        MOV A,AD_CNT            ;;
        MOV B,#8                ;;
        DIV AB                  ;;
        ADD A,#ADFLAG0          ;;
        MOV R0,A                ;;
        JB F0,LOAD_ADF1         ;;
LOAD_ADF0:                      ;;
        MOV A,B                 ;;
        CALL BIT_TRANS          ;;
        CPL A                   ;;
        ANL A,@R0               ;;
        MOV @R0,A               ;;
        RET                     ;;
LOAD_ADF1:                      ;;
        MOV A,B                 ;;
        CALL BIT_TRANS          ;;
        ORL A,@R0               ;;
        MOV @R0,A               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;LOAD_AD_STATUS:
;       MOV DPTR,#ADIN_ADDR+64
;       MOV A,ADFLAG0
;       XRL A,#01101110B
;       MOVX @DPTR,A
;       INC DPTR
;       MOV A,ADFLAG1
;       XRL A,#10101001B
;       MOVX @DPTR,A
;       INC DPTR
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;       MOV A,ADFLAG2
;       XRL A,#11101111B
;       MOVX @DPTR,A
;       INC DPTR
;       MOV A,ADFLAG3
;       XRL A,#01011011B
;       MOVX @DPTR,A
;       INC DPTR
;       RET

LOAD_AD_STATUS:
        MOV DPTR,#ADIN_ADDR+64
        MOV A,ADFLAG0
        XRL A,#10000001B
        MOVX @DPTR,A
        INC DPTR
        MOV A,ADFLAG1
        XRL A,#01110111B
        MOVX @DPTR,A
        INC DPTR
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,ADFLAG2
        XRL A,#00000000B
        MOVX @DPTR,A
        INC DPTR
        MOV A,ADFLAG3
        XRL A,#00000000B
        MOVX @DPTR,A
        INC DPTR
        RET





OPDIR_TBL:
        INC A
        MOVC A,@A+PC
        RET
        DB 0,1,1,1,0,1,1,0,1,1,1,1,1,0,1,1
;;      DB 0,1,1,1,0,1,1,0,1,1,1,1,1,0,0,0
        DB 1,1,1,1,0,1,1,1,1,1,0,1,1,0,1,0








;                            * *   * *
;                        + -   +   + - +
;          +             2 1 + 1   2 1 1
;          5             5 5 5 5   4 5 5
;       DB 0,1,1,1,0,1,1,0,1,1,1,1,1,0,0,1
        DB 1,1,1,1,0,1,1,1,0,1,1,1,1,0,1,0
        DB 1,1,1,1,0,1,1,1,0,1,0,1,1,0,1,0

;          *             *  *           *
;       DB 0,1,1,1,0,1,1,0, 1,1,1,1,1,0,0,1
;       DB 1,1,1,1,0,1,1,1, 0,1,1,1,1,0,1,0

;       DB 1,1,1,1,0,1,1,1, 0,1,0,1,1,0,1,0
;       DB 1,1,1,1,0,1,1,1 ,1,1,0,1,1,0,1,0
                            *


;       DB 0,1,1,1,0,1,1,0, 1,1,1,1,1,0,0,1
;       DB 1,1,1,1,0,1,1,1 ,1,1,0,1,1,0,1,0










OPDIR2_TBL:
        INC A
        MOVC A,@A+PC
        RET
;                             * *   * *
;                        +  -   +   + - +
;          +             2  1 + 1   2 1 1
;          5             5  5 5 5   4 5 5
        DB 1,1,1,1,0,1,1,1, 0,1,0,1,1,0,1,0
        DB 1,1,1,1,0,1,1,1, 0,1,0,1,1,0,1,0
















NOPPQ:
        NOP
        RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHK_AD:
        PUSH IN0
        PUSH IN1
        PUSH IN2
        PUSH IN3
        PUSH IN7
        PUSH IN8

        MOV IN7,ERROUT0
        MOV IN8,ERROUT1
        MOV IN0,ADFLAG0
        MOV IN1,ADFLAG1
        MOV IN2,ADFLAG2
        MOV IN3,ADFLAG3
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#XINP0_ADDR
        MOVX A,@DPTR
        JNB TUBE2_F,CHK_AD1
        MOV C,ACC.0               ;PUS VOLT
        ORL C,IN0.1
        MOV IN0.1,C

        MOV C,ACC.1               ;PUS WIDTH
        ORL C,IN0.2
        MOV IN0.2,C

        MOV C,ACC.2               ;AVE BODY CURRENT
        ORL C,IN0.3
        MOV IN0.3,C

        MOV C,ACC.3               ;LOW BIOS
        ORL C,IN0.4
        MOV IN0.4,C

        MOV C,ACC.4               ;HVPS HIGH
        ORL C,IN0.5
        MOV IN0.5,C

        MOV C,ACC.5               ;HVPS OVER CURRENT
        ORL C,IN0.6
        MOV IN0.6,C

        MOV C,ACC.6               ;PUS DUTY
        ORL C,IN1.3
        MOV IN1.3,C
CHK_AD1:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,ACC.7               ;PUS VOLT
        ORL C,IN2.1
        MOV IN2.1,C

        MOV DPTR,#XINP1_ADDR
        MOVX A,@DPTR
        MOV C,ACC.0               ;PUS WIDTH
        ORL C,IN2.2
        MOV IN2.2,C

        MOV C,ACC.1               ;AVE BODY CURRENT
        ORL C,IN2.3
        MOV IN2.3,C

        MOV C,ACC.2               ;LOW BIOS
        ORL C,IN2.4
        MOV IN2.4,C

        JB TUBE2_F,CHK_AD1A

        MOV C,ACC.3               ;HVPS HIGH
        ORL C,IN2.5
        MOV IN2.5,C

        MOV C,ACC.4               ;HVPS OVER CURRENT
        ORL C,IN2.6
        MOV IN2.6,C

        JMP CHK_AD1B

CHK_AD1A:
        MOV C,ACC.3
        ORL C,IN1.4
        MOV IN1.4,C

        MOV C,ACC.4
        ORL C,IN3.4
        MOV IN3.4,C
CHK_AD1B:

        MOV C,ACC.5               ;PUS DUTY
        ORL C,IN3.3
        MOV IN3.3,C
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB ACC.7,$+5
        CLR CROWBAR_FIRED_OF

        JB TUBE2_F,CHK_AD2
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P5V_PS_NORM_EF
        JNB IN1.1,$+5
        SETB P5V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P25V_PS_NORM_EF
        JNB IN1.4,$+5
        SETB P25V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR N15V_PS_NORM_EF
        JNB IN1.5,$+5
        SETB N15V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P15V_PS_NORM_EF
        JNB IN1.2,$+5
        SETB P15V_PS_NORM_EF
        JMP CHK_AD3
CHK_AD2:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P5V_PS_NORM_EF
        JNB IN0.0,$+5
        SETB P5V_PS_NORM_EF
        JNB IN2.0,$+5
        SETB P5V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P25V_PS_NORM_EF
        JNB IN0.7,$+5
        SETB P25V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR N15V_PS_NORM_EF
        JNB IN1.0,$+5
        SETB N15V_PS_NORM_EF
        JNB IN3.0,$+5
        SETB N15V_PS_NORM_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR P15V_PS_NORM_EF
        JNB IN1.6,$+5
        SETB P15V_PS_NORM_EF
        JNB IN3.6,$+5
        SETB P15V_PS_NORM_EF
CHK_AD3:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR RADIATION_EF         ;;
        JB TUBE2_F,CHK_AD3A      ;;
        MOV B,IN7_BB             ;;
        JB B.0,$+5               ;;
        SETB RADIATION_EF        ;;
        JMP CHK_AD3B             ;;
CHK_AD3A:                        ;;
        JNB IN2.7,$+5            ;;
        SETB RADIATION_EF        ;;
CHK_AD3B:                        ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR TWT1_FB_ON_EF        ;;
        JNB IN0.4,$+5            ;;
        SETB TWT1_FB_ON_EF       ;; LOW FIL TUBE1 USE ALSO
        CLR TWT2_FB_ON_EF        ;;
        JNB IN2.4,$+5            ;;
        SETB TWT2_FB_ON_EF       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR FL_HV_HIGH_EF        ;;
        JNB TUBE2_F,CHK_AD4      ;;
        JNB IN0.5,$+5            ;;
        SETB FL_HV_HIGH_EF       ;;
CHK_AD4:                         ;;
        JNB IN2.5,$+5            ;;
        SETB FL_HV_HIGH_EF       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHK_AD_TRIG:                     ;;
        CLR  CB_TRIG_F0          ;;
        JNB TUBE2_F,CHK_AD_TRIG0 ;;
        JNB IN0.1,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN0.3,$+5            ;;<<ADD CANCEL REMARK 2011,10,20
        SETB CB_TRIG_F0          ;;<<ADD CANCEL REMARK 2011,10,20
        JNB IN0.2,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN0.4,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN0.5,$+5            ;;
        SETB CB_TRIG_F0          ;;
CHK_AD_TRIG0:                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB IN2.1,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN2.3,$+5            ;;<<ADD CANCEL REMARK 2011,10,20
        SETB CB_TRIG_F0          ;;<<ADD CANCEL REMARK 2011,10,20
        JNB IN2.2,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN2.4,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JNB IN2.5,$+5            ;;
        SETB CB_TRIG_F0          ;;
        JB EMER_OFF_IF,$+5       ;;
        SETB CB_TRIG_F0          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB CB_TRIG_F0,$+6        ;;
        MOV CB_TRIG_CNT,#0       ;;
        JNB CB_TRIG_F0,$+5       ;;
        INC CB_TRIG_CNT          ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,CB_TRIG_CNT        ;;
        JZ CHK_AD_NOTRIG1        ;;
        CLR C                    ;;
        SUBB A,#3                ;;TRIG TIME
        JNC CHK_AD_NOTRIG        ;;
        SETB CB_TRIG_F1          ;;
        JMP CHK_AD_TRIG1         ;;
CHK_AD_NOTRIG:                   ;;
        MOV CB_TRIG_CNT,#250     ;;
CHK_AD_NOTRIG1:                  ;;
        CLR CB_TRIG_F1           ;;
CHK_AD_TRIG1:                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR FL_HV_INHIB_EF       ;;
        JNB CB_TRIG_F0,$+5       ;;CROWBAR
        SETB FL_HV_INHIB_EF      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB TUBE2_F,CHK_AD5      ;;
        JNB IN0.6,$+5            ;;
        SETB FL_HV_INHIB_EF      ;;
CHK_AD5:                         ;;
        JNB IN2.6,$+5            ;;OVER CUR
        SETB FL_HV_INHIB_EF      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB TUBE2_F,CHK_AD6       ;;
        JNB IN0.4,$+5            ;;LOW FIL (TWO TUBE NO USE)
        SETB FL_HV_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHK_AD6:                         ;;
        CLR FL_HV_LOW_EF         ;;
        CLR FL_HV_LOW_BF         ;;<<ADD 2005,07,14 CHAGNGE _EF TO _BF
        JNB TUBE2_F,CHK_AD7      ;;
        JNB IN1.7,$+5            ;;
        SETB FL_HV_LOW_BF        ;;<<2005,07,14 CHAGNGE _EF TO _BF
CHK_AD7:                         ;;
        JNB IN3.7,$+5            ;;
        SETB FL_HV_LOW_BF        ;;<<2005,07,14 CHAGNGE _EF TO _BF
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB FL_HV_LOW_BF,$+6      ;;<<ADD 2005,07,14
        MOV FL_HV_LOW_CNT,#0     ;;<<
        INC FL_HV_LOW_CNT        ;;<<
        MOV A,FL_HV_LOW_CNT      ;;<<
        JNZ $+4                  ;;<<
        DEC FL_HV_LOW_CNT        ;;<<
        MOV A,FL_HV_LOW_CNT      ;;<<
        CLR C                    ;;<<
        SUBB A,#3                ;;<<
        JC $+4                   ;;<<
        SETB FL_HV_LOW_EF        ;;<<
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR FL_PS_INHIB_EF       ;;
        JNB CB_TRIG_F0,$+5       ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB FL_HV_INHIB_EF,$+5   ;;
        SETB FL_PS_INHIB_EF      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB TUBE2_F,CHK_AD8      ;;
        JNB IN1.5,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN1.4,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN1.3,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN1.2,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB IN1.1,$+5            ;;<<ADD CANCEL REMARK 2011,10,20
        SETB FL_PS_INHIB_EF      ;;<<ADD CANCEL REMARK 2011,10,20
        JNB IN0.3,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB IN1.7,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
CHK_AD8:                         ;;
        JNB IN3.5,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN3.4,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN3.3,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
        JNB IN3.2,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB IN3.1,$+5            ;;<<ADD CANCEL REMARK 2011,10,20
        SETB FL_PS_INHIB_EF      ;;<<ADD CANCEL REMARK 2011,10,20
        JNB IN2.3,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB IN3.7,$+5            ;;
        SETB FL_PS_INHIB_EF      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHK_FAULT:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB FAULT_RESET_OF,CHK_FAULT1
        SETB FAULT_EF
        CLR A
        MOV ERRLATCH0,A
        MOV ERRLATCH1,A
        MOV ERRLATCH2,A
        MOV ERRLATCH3,A
        MOV IN0,A
        MOV IN1,A
        MOV IN2,A
        MOV IN3,A
        MOV A,#01001011B       ;BIT0 IS WINDOW ARC RESET
        MOV DPTR,#COUT0_ADDR   ;BIT1 NO CONNECT
        MOVX @DPTR,A           ;BIT2,5 NO USE
        JMP CHK_FAULT2         ;BIT3,6 RESET
CHK_FAULT1:                    ;BIT4,7 CROWBAR
        MOV A,#00000000B
        MOV C,CB_TRIG_F1
        MOV ACC.7,C
        MOV ACC.4,C
        MOV DPTR,#COUT0_ADDR
        MOVX @DPTR,A
CHK_FAULT2:
        MOV A,IN0
        ORL A,ERRLATCH0
        MOV ERRLATCH0,A
        MOV A,IN1
        ORL A,ERRLATCH1
        JNB FL_ENABLE_OF,$+5       ; BYPASS_HVLOW1
        ANL A,#01111111B
        MOV ERRLATCH1,A
        ;;;;;;;;;;;;;;;;;;;;;
        MOV A,IN2
        ORL A,ERRLATCH2
        MOV ERRLATCH2,A
        MOV A,IN3
        ORL A,ERRLATCH3
        JNB FL_ENABLE_OF,$+5       ; BYPASS_HVLOW1
        ANL A,#01111111B
        MOV ERRLATCH3,A
        ;;;;;;;;;;;;;;;;;;;;;
        JNB TUBE2_F,CHK_FAULT3
        MOV A,ERRLATCH0
        ANL A,#01111110B
        JZ $+4
        CLR FAULT_EF
        MOV A,ERRLATCH1
        ANL A,#10111110B
        JZ $+4
        CLR FAULT_EF
        JMP CHK_FAULT4
CHK_FAULT3:
        MOV A,ERRLATCH0
        ANL A,#00010000B
        JZ $+4
        CLR FAULT_EF
CHK_FAULT4:
        MOV A,ERRLATCH2
        ANL A,#01111110B
        JZ $+4
        CLR FAULT_EF
        MOV A,ERRLATCH3
        ANL A,#10111110B
        JZ $+4
        CLR FAULT_EF
        JB  FAULT_SIGNAL_IF,$+5
        CLR FAULT_EF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV ERROUT0,IN7
        MOV ERROUT1,IN8
        POP IN8
        POP IN7
        POP IN3
        POP IN2
        POP IN1
        POP IN0

        RET

SPEED_RST:
        MOV DPTR,#INP1_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#01111110B        ;;
        JB ACC.4,NOSPRST
        JB RMTRST_F,$+4
        RET
        CLR RMTRST_F
        MOV PUSHIN_BUF,#0AFH
        MOV PUSHIN_CNT,#0
        RET
NOSPRST:
        SETB RMTRST_F
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_INPUT_TEST:		;;
        MOV DPTR,#INP0_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN0,A 	        ;;
        MOV DPTR,#INP1_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN1,A 	        ;;
        MOV DPTR,#INP2_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN2,A 	        ;;
        MOV DPTR,#INP3_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN3,A 	        ;;
        MOV DPTR,#INP4_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN4,A 	        ;;
        MOV DPTR,#INP5_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN5,A 	        ;;
        MOV DPTR,#INP6_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN6,A 	        ;;
        MOV DPTR,#INP7_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN7,A 	        ;;
        MOV DPTR,#XINP0_ADDR	;;
        MOVX A,@DPTR		;;
	MOV XC0,A		;;
        MOV DPTR,#XINP1_ADDR	;;
        MOVX A,@DPTR		;;
	MOV XC1,A		;;
	RET			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_INPUT:                     ;;
        MOV CHANG_CNT,#0        ;;
LOADI2:                         ;;
        MOV DPTR,#INP0_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN0_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,ADFLAG1           ;;
        MOV DPTR,#INP1_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#01111110B        ;;
        JB TUBE2_F,LOADI2A      ;;
        MOV C,B.0               ;;
        MOV ACC.7,C             ;;
LOADI2A:                        ;;
        MOV IN1_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,ADFLAG0           ;;
        XRL A,#255
        MOV DPTR,#INP2_ADDR     ;;
        MOVX A,@DPTR            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB TUBE2_F,LOADI2B      ;;
        MOV C,B.0               ;;
        MOV ACC.1,C             ;;
        MOV C,B.7               ;;
        MOV ACC.3,C             ;;
        MOV B,ADFLAG1           ;;
        XRL B,#255
        MOV C,B.6               ;;
        MOV ACC.4,C             ;;
LOADI2B:                        ;;
        MOV IN2_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP3_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN3_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP4_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN4_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP5_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN5_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP6_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV IN6_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP7_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#11000000B        ;;
        MOV IN7_B,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,IN0_B             ;;
        ADD A,IN1_B             ;;
        ADD A,IN2_B             ;;
        ADD A,IN3_B             ;;
        ADD A,IN4_B             ;;
        ADD A,IN5_B             ;;
        ADD A,IN6_B             ;;
        ADD A,IN7_B             ;;
        MOV B,A                 ;;
        XRL A,IN0_BUF           ;;
        JZ RETEST               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV IN0_BUF,B           ;;
        MOV IN0_CNT,#0          ;;
        INC CHANG_CNT           ;;
        MOV A,CHANG_CNT         ;;
        CLR C                   ;;
        SUBB A,#35              ;;
        JNC LOADI3              ;;
        JMP LOADI2              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RETEST:                         ;;
        INC IN0_CNT             ;;
        MOV A,IN0_CNT           ;;
        CLR C                   ;;
        SUBB A,#30              ;;
        JNC $+5                 ;;
        LJMP LOADI2             ;;
        DEC IN0_CNT             ;;
LOADI3:                         ;;
        MOV IN0,IN0_B           ;;
        MOV IN1,IN1_B           ;;
        MOV IN2,IN2_B           ;;
        MOV IN3,IN3_B           ;;
        MOV IN4,IN4_B           ;;
        MOV IN5,IN5_B           ;;
        MOV IN6,IN6_B           ;;
        MOV IN7_BB,IN7_B        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,IN7_B             ;;<< ADD 2005,07,14
        CLR RMT_POWERON_IF      ;;<<
        JB ACC.6,$+5            ;;<<
        SETB RMT_POWERON_IF     ;;<<
        CLR RMT_BATTLE_IF       ;;<<
        JB ACC.7,$+5            ;;<<
        SETB RMT_BATTLE_IF      ;;<<
;        JB ACC.7,$+5            ;;<<
;        CLR BATTLE_SHORT_IF     ;;<<
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB RMT_BATTLE_IF,RMT_BS_RET
	JB LOCAL_CTL_IF,RMT_BS_RET
	CLR BATTLE_SHORT_IF
RMT_BS_RET:

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,PUSHIN_BUF        ;;
        JZ RETEST1              ;;
        MOV A,PUSHIN_BUF        ;;
        CJNE A,#38H,$+5         ;;
        CLR POWER_ON_IF         ;;
        CJNE A,#49H,$+5         ;;
        CLR POWER_OFF_IF        ;;
        CJNE A,#5AH,$+5         ;;
        CLR HV_ON_IF            ;;
        CJNE A,#6BH,$+5         ;;
        CLR HV_OFF_IF           ;;
        CJNE A,#7CH,$+5         ;;
        CLR PULSING_ON_IF       ;;
        CJNE A,#8DH,$+5         ;;
        CLR PULSING_OFF_IF      ;;
        CJNE A,#9EH,$+5         ;;
        SETB LL_TF_RST_IF       ;;
        CJNE A,#AFH,$+5         ;;
        CLR REMOTE_F_RST_IF     ;;%
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CJNE A,#8EH,INADDX          ;;
        MOV DPTR,#TIMER_SET_ADDR+2  ;;
        MOVX A,@DPTR                ;;
        MOV TIMER1L,A               ;;
        INC DPTR                    ;;
        MOVX A,@DPTR                ;;
        MOV TIMER1H,A               ;;
        SETB TIMEOUT_CF             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#TIMER_SET_ADDR+0  ;;
        MOVX A,@DPTR                ;;
        MOV TIMER0L,A               ;;
        INC DPTR                    ;;
        MOVX A,@DPTR                ;;
        MOV TIMER0H,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INADDX:                         ;;
        CJNE A,#13H,$+5         ;;
        CLR EMER_OFF_IF         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC PUSHIN_CNT0
        MOV A,PUSHIN_CNT0
        CLR C
        SUBB A,#4
        JC RETEST1
        MOV PUSHIN_CNT0,#0
        INC PUSHIN_CNT          ;;
        MOV A,PUSHIN_CNT        ;;
        CLR C                   ;;
        SUBB A,#250             ;;
        JC RETEST1              ;;
        MOV PUSHIN_BUF,#0       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RETEST1:                        ;;
        MOV A,ERROUT0           ;;
        CPL A                   ;;
        MOV IN7,A               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,ERROUT1           ;;
        CPL A                   ;;
        MOV IN8,A               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,HV_READY_OF       ;;
        MOV HV_RDY_IF,C         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*3 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,IN0               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN0,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*4 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN1               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN1,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*5 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN2               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN2,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*6 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN3               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN3,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*7 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN4               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN4,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*8 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN5               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN5,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*9 ;;
        CALL MASK_PRG           ;;
        ANL A,#00111111B        ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;


        MOV A,IN6               ;;
        MOV B,A                 ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.6               ;;EMER_OFF_IF
        MOV A.6,C               ;;
        MOV C,B.7               ;;FAULT_SIGNAL_IF
        MOV A.7,C               ;;
        MOV IN6,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*10 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN7               ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV IN7,A               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*11;;
        CALL MASK_PRG           ;;
        ANL A,#00001111B        ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,IN8               ;;
        MOV B,A                 ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,B.4               ;;
        MOV A.4,C               ;;
        MOV C,B.5               ;;
        MOV A.5,C               ;;
        MOV C,B.6               ;;
        MOV A.6,C               ;;
        MOV C,B.7               ;;
        MOV A.7,C               ;;
        MOV IN8,A               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_ADA:                       ;;
        INC AD_CNT              ;;
        MOV A,AD_CNT            ;;
        CLR C                   ;;
        SUBB A,#32              ;;
        JC $+5                  ;;
        MOV AD_CNT,#0           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        ANL A,#00001111B        ;;
        CJNE A,#00001111B,$+5   ;;
        MOV A,#5                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,#4                ;;
        MUL AB                  ;;
        ADD A,#C0H              ;;
        MOV P2,A                ;;
        CALL ADFILT             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#ADIN_ADDR     ;;
        MOV A,AD_CNT            ;;
        MOV B,#2                ;;
        MUL AB                  ;;
        CALL ADDDPTR            ;;
        MOV A,R2                ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,R3                ;;
        MOVX @DPTR,A            ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA:                         ;;
        SETB JA1                ;;
        INC TXDATA_BIT          ;;
        MOV A,TXDATA_BIT        ;;
        CLR C                   ;;
        SUBB A,#8               ;;
        JC TXDATA0              ;;
        MOV TXDATA_BIT,#0       ;;
        INC TXDATA_BYTE         ;;
        MOV A,TXDATA_BYTE       ;;
        CLR C                   ;;
        SUBB A,#70              ;;;67
        JC TXDATA0              ;;
        MOV TXDATA_BYTE,#0      ;;
        MOV TXDATA_CHK,#0       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA0:                        ;;
        MOV A,TXDATA_BYTE       ;;
        CLR C                   ;;
        SUBB A,#66              ;;
        JC $+3                  ;;
        RET                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TXDATA_BIT        ;;
        JZ $+5                  ;;
        LJMP TXDATA_OUT         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TXDATA_BYTE       ;;
        JNZ TXDATA1             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV TXDATA_MOD,TXDATA_MODB
        CALL LOADTX             ;;
        MOV B,TXDATA_MOD        ;;
        MOV A,#38H              ;;
        JNB B.0,$+5             ;;
        ADD A,#11H              ;;
        JNB B.1,$+5             ;;
        ADD A,#22H              ;;
        JNB B.2,$+5             ;;
        ADD A,#44H              ;;
        MOV TXDATA_BUF,A        ;;
        ADD A,TXDATA_CHK        ;;
        MOV TXDATA_CHK,A        ;;
        JMP TXDATA_OUT          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA1:                        ;;
        MOV A,TXDATA_BYTE       ;;
        CJNE A,#65,TXDATA2      ;;24      CHKSUM
        MOV A,TXDATA_CHK        ;;
        MOV TXDATA_BUF,A        ;;
        JMP TXDATA_OUT          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA2:                        ;;
        DEC A                   ;;
        MOV DPTR,#TXDATA_ADDR   ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV TXDATA_BUF,A        ;;
        ADD A,TXDATA_CHK        ;;
        MOV TXDATA_CHK,A        ;;
        JMP TXDATA_OUT          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
NOPP7:
        NOP
        RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA_OUT:                     ;;
        MOV A,TXDATA_BIT        ;;
        CALL BIT_TRANS          ;;
        ANL A,TXDATA_BUF        ;;
        JNZ $+4                 ;;
        CLR JA3                 ;;
        JZ $+4                  ;;
        SETB JA3                ;;
        NOP                     ;;
        NOP
        NOP
        NOP
        NOP
        CLR JA1                 ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOADTX:                         ;;
        MOV R2,#12              ;;
        MOV DPTR,#TXDATA_ADDR   ;;
        MOV R0,#OUT0_ADR        ;;
LOADTX1:                        ;;
        MOV A,@R0               ;;
        MOVX @DPTR,A            ;;
        INC R0                  ;;
        INC DPTR                ;;
        DJNZ R2,LOADTX1         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,ERRLATCH2         ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,ERRLATCH3         ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TIMER1L           ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,TIMER1H           ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TXDATA_MOD        ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,ERRLATCH0         ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,ERRLATCH1         ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,XC0	        ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,XC1               ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV R2,#10              ;;
LOADTX2:                        ;;
        CLR A                   ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        DJNZ R2,LOADTX2         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR A                   ;;
        MOV C,SMOD_F            ;;
        MOV ACC.0,C             ;;
	MOV C,FAC_F
        MOV ACC.1,C             ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TXDATA_MOD        ;;
        JZ $+5                  ;;
        LJMP LOADTX3            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV R0,DPL              ;;
        MOV R1,DPH              ;;
        MOV DPTR,#ADIN_ADDR+9*2 ;;     +5
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+10*2 ;     +15
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+13*2;;     -15
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+12*2;;     +25
        CALL TDRB2              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#ADIN_ADDR+0*2 ;;   +5
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+14*2;;   +15
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+8*2 ;;   -15
        CALL TDRB2              ;;
        MOV DPTR,#ADIN_ADDR+7*2 ;;   +25
        CALL TDRB2              ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOADTX3:                        ;;
        CJNE A,#4,LOADTX4       ;;
        MOV R2,#10              ;;
        MOV R0,#TIMER0L         ;;
LOADTX3A:                       ;;
        MOV A,@R0               ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        INC R0                  ;;
        DJNZ R2,LOADTX3A        ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOADTX4:                        ;;
        MOV R0,DPL              ;;
        MOV R1,DPH              ;;
        MOV A,TXDATA_MOD        ;;
        CJNE A,#1,$+6           ;;
        MOV DPTR,#MASK_ADDR     ;;
        CJNE A,#2,$+6           ;;
        MOV DPTR,#ADIN_ADDR     ;;
        CJNE A,#3,$+6           ;;
        MOV DPTR,#ADIN_ADDR+32  ;;
        CJNE A,#5,$+6           ;;
        MOV DPTR,#ADSET_ADDR    ;;
        CJNE A,#6,$+6           ;;
        MOV DPTR,#ADSET_ADDR+32 ;;
        CJNE A,#7,$+6           ;;
        MOV DPTR,#TIMER_SET_ADDR;;
        MOV R4,#16              ;;
LOADTX4A:                       ;;
        CALL TDRB2              ;;
        DJNZ R4,LOADTX4A        ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TDRB2:                          ;;
        MOVX A,@DPTR            ;;
        MOV R2,A                ;;
        INC DPTR                ;;
        MOVX A,@DPTR            ;;
        MOV R3,A                ;;
        INC DPTR                ;;
        PUSH DPL                ;;
        PUSH DPH                ;;
        MOV DPL,R0              ;;
        MOV DPH,R1              ;;
        MOV A,R2                ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV A,R3                ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        MOV R0,DPL              ;;
        MOV R1,DPH              ;;
        POP DPH                 ;;
        POP DPL                 ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;






;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232:                          ;;
        MOV A,FLAGX             ;;
        ANL A,#00000010B        ;;
        JNZ $+3                 ;;
        RET                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB TI,$+4               ;;
        RET                     ;;
        MOV A,TX232_MOD         ;;
        CJNE A,#0,$+6           ;;
        LJMP TX232A             ;;
        CJNE A,#1,$+6           ;;
        LJMP TX232B             ;;
        CJNE A,#2,$+6           ;;
        LJMP TX232C             ;;
        CJNE A,#3,$+6           ;;
        LJMP TX232D             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232A:                         ;;
        INC TX232_CNT           ;;
        CLR C                   ;;
        SUBB A,#27              ;;
        JC $+5                  ;;
        MOV TX232_CNT,#0        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TX232_CNT         ;;
        CJNE A,#0,TX232A1       ;;
        MOV CHKSUM0,#0          ;;
        MOV CHKSUM1,#0          ;;
        MOV B,#38H              ;;
        SETB TX232_F            ;;
        JMP TX232_OUT           ;;
TX232A1:                        ;;
        CJNE A,#25,TX232A2      ;;
        MOV B,CHKSUM0           ;;
        JMP TX232_OUT           ;;
TX232A2:                        ;;
        CJNE A,#26,TX232A3      ;;
        MOV B,CHKSUM1           ;;
        MOV TX232_CNT,#255      ;;
        CLR TX232_F             ;;
        JMP TX232_OUT           ;;
TX232A3:                        ;;
        MOV A,TX232_CNT         ;;
        DEC A                   ;;
        ADD A,#OUT0_ADR         ;;
        MOV R0,A                ;;
        MOV A,@R0               ;;
        MOV B,A                 ;;
        CALL ADD_CHKSUM         ;;
        JMP TX232_OUT           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232B:                         ;;
        INC TX232_CNT           ;;
        CLR C                   ;;
        SUBB A,#71              ;;
        JC $+5                  ;;
        MOV TX232_CNT,#0        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TX232_CNT         ;;
        CJNE A,#0,TX232B1       ;;
        MOV CHKSUM0,#0          ;;
        MOV CHKSUM1,#0          ;;
        MOV B,#49H              ;;
        SETB TX232_F            ;;
        JMP TX232_OUT           ;;
TX232B1:                        ;;
        CJNE A,#69,TX232B2      ;;
        MOV B,CHKSUM0           ;;
        JMP TX232_OUT           ;;
TX232B2:                        ;;
        CJNE A,#70,TX232B3      ;;
        MOV B,CHKSUM1           ;;
        MOV TX232_CNT,#255      ;;
        CLR TX232_F             ;;
        JMP TX232_OUT           ;;
TX232B3:                        ;;
        MOV DPTR,#ADIN_ADDR     ;;
        MOV A,TX232_CNT         ;;
        DEC A                   ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV B,A                 ;;
        CALL ADD_CHKSUM         ;;
        JMP TX232_OUT           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232C:                         ;;
        INC TX232_CNT           ;;
        CLR C                   ;;
        SUBB A,#93              ;;
        JC $+5                  ;;
        MOV TX232_CNT,#0        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TX232_CNT         ;;
        CJNE A,#0,TX232C1       ;;
        MOV CHKSUM0,#0          ;;
        MOV CHKSUM1,#0          ;;
        MOV B,#97H              ;;
        SETB TX232_F            ;;
        JMP TX232_OUT           ;;
TX232C1:                        ;;
        CJNE A,#91,TX232C2      ;;
        MOV B,CHKSUM0           ;;
        JMP TX232_OUT           ;;
TX232C2:                        ;;
        CJNE A,#92,TX232C3      ;;
        MOV B,CHKSUM1           ;;
        MOV TX232_CNT,#255      ;;
        CLR TX232_F             ;;
        JMP TX232_OUT           ;;
TX232C3:                        ;;
        MOV DPTR,#ADSET_ADDR    ;;
        MOV A,TX232_CNT         ;;
        DEC A                   ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV B,A                 ;;
        CALL ADD_CHKSUM         ;;
        JMP TX232_OUT           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232D:                         ;;
        INC TX232_CNT           ;;
        CLR C                   ;;
        SUBB A,#27              ;;
        JC $+5                  ;;
        MOV TX232_CNT,#0        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,TX232_CNT         ;;
        CJNE A,#0,TX232D1       ;;
        MOV CHKSUM0,#0          ;;
        MOV CHKSUM1,#0          ;;
        MOV B,#86H              ;;
        SETB TX232_F            ;;
        JMP TX232_OUT           ;;
TX232D1:                        ;;
        CJNE A,#25,TX232D2      ;;
        MOV B,CHKSUM0           ;;
        JMP TX232_OUT           ;;
TX232D2:                        ;;
        CJNE A,#26,TX232D3      ;;
        MOV B,CHKSUM1           ;;
        MOV TX232_CNT,#255      ;;
        CLR TX232_F             ;;
        JMP TX232_OUT           ;;
TX232D3:                        ;;
        MOV DPTR,#MASK_ADDR     ;;
        MOV A,TX232_CNT         ;;
        DEC A                   ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV B,A                 ;;
        CALL ADD_CHKSUM         ;;
        JMP TX232_OUT           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_OUT:                      ;;
        CLR TI                  ;;
        MOV A,TX232_CNT         ;;
        JNZ TX232_OUT1          ;;
        MOV A,B                 ;;
        MOV C,P                 ;;
        MOV TB8,C               ;;
        MOV SBUF,A              ;;
        RET                     ;;
TX232_OUT1:                     ;;
        MOV A,B                 ;;
        MOV C,P                 ;;
        CPL C                   ;;
        MOV TB8,C               ;;
        MOV SBUF,A              ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADD_CHKSUM:                     ;;
        ADD A,CHKSUM0           ;;
        MOV CHKSUM0,A           ;;
        CLR A                   ;;
        ADDC A,CHKSUM1          ;;
        MOV CHKSUM1,A           ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



TEST_TX232:
        MOV A,#51H
        CALL TX232_PRG
        CALL DLYMS
        JMP TEST_TX232



TEST_INPUT:
        MOV DPTR,#INP0_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP1_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP2_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP3_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP4_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP5_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP6_ADDR
        MOVX A,@DPTR
        MOV DPTR,#INP7_ADDR
        MOVX A,@DPTR
        JMP TEST_INPUT

TEST_ADA:
        CALL INPUTADA
        CALL DLYMS
        JMP TEST_ADA

TEST_ADB:
        CALL INPUTADB
        CALL DLYMS
        JMP TEST_ADB



NOPP5:
        NOP
        NOP
        RET
PROCESS:
;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LVPS_RECT_EN:                         ;;
        MOV C,POWER_ON_IF             ;;LOW ON
        CPL C                         ;;
        ANL C,LOCAL_CTL_IF            ;;LOCAL=1
        MOV F0,C                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,KEEP_ALIVE_IF           ;;ACTIVE LOW
        CPL C                         ;;
        ANL C,RMT_POWERON_IF          ;;
        MOV F1,C                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LOCAL_CTL_IF            ;;REMOTE LOW
        CPL C                         ;;
        ANL C,F1                      ;;
        ORL C,F0                      ;;
        JNC $+4                       ;;
        CLR LVPS_RECT_EN_OF           ;;POWER ON
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,POWER_OFF_IF            ;;
        CPL C                         ;;
        ANL C,LOCAL_CTL_IF            ;;
        MOV F0,C                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        ANL C,KEEP_ALIVE_IF           ;;		<<add;2007,3,1	
        ANL C,RMT_POWERON_IF          ;;<< 2005,07,16	<<add;2007,3,1 
        ORL C,F0                      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CPL C                         ;;
        ANL C,CVABLE_CF               ;;
        JC $+4                        ;;
        SETB LVPS_RECT_EN_OF          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
HV_ENABLE:                            ;;
        MOV C,NORMAL_MODE_IF          ;;
        JC $+5                        ;;
        MOV NORMAL_CNT,#0             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,HV_ON_IF                ;;
        CPL C                         ;;
        ANL C,LOCAL_CTL_IF            ;;
        MOV F0,C                      ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        MOV F1,C                      ;;
        MOV C,NORMAL_MODE_IF          ;;
        CPL C                         ;;
        ANL C,F1                      ;;
        ORL C,F0                      ;;
        JNC $+4                       ;;
        CLR HV_ENABLE_OF              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,HV_OFF_IF               ;;
        CPL C                         ;;
        ANL C,LOCAL_CTL_IF            ;;
        MOV F0,C                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,NORMAL_CNT              ;; NORMAL OFF(MUST OVER 30 MSEC)
        CLR C                         ;;
        SUBB A,#3                     ;;
        JNC BNORM                     ;;
        CLR C                         ;;
        JMP BNORM1                    ;;
BNORM:                                ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        ANL C,NORMAL_MODE_IF          ;;
BNORM1:                               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        ORL C,F0                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        ORL C,FL_HV_INHIB_CF          ;;------G
        ORL C,HV_RDY_IF               ;;
        CPL C                         ;;
        ANL C,ABLE_CF                 ;;
        JC $+4                        ;;
        SETB HV_ENABLE_OF             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB AIR_TEMP0_IF,$+6           ;;<<20180412
        MOV AIR_TEMP0_TIM,#0		  ;;<<20180412
        JB BEAM_BOOSTER_IF,$+6        ;;<<20180412
        MOV AIR_TEMP0_TIM,#0		  ;;<<20180412
        MOV A,AIR_TEMP0_TIM           ;;<<20180412 
        CLR C                         ;;<<20180412
        SUBB A,#180                   ;;<<20180412
        JC HVE_2                      ;;<<20180412
        JNB AIR_TEMP0_IF,HVE_1        ;;<<20180326
		SETB HV_ENABLE_OF             ;;<<20180326   
HVE_1:								  ;;<<20180326	
        JNB BEAM_BOOSTER_IF,HVE_2     ;;<<20180326
		SETB HV_ENABLE_OF             ;;<<20180326   
HVE_2:								  ;;<<20180326	
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB HV_ENABLE_OF,$+6          ;;;;<<ADD 2005,07,14
        MOV PULSE_ENABLE_CNT,#0       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PULSE_TRIG:                           ;;
        MOV C,PULSING_ON_IF           ;;
        CPL C                         ;;
        ANL C,LOCAL_CTL_IF            ;;
        MOV F0,C                      ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        MOV F1,C                      ;;
        MOV C,NORMAL_MODE_IF          ;;
        CPL C                         ;;
        ANL C,F1                      ;;
        ORL C,F0                      ;;
        JNC $+4                       ;;
        CLR PULSE_TRIG_OF             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        ORL C,PULSING_OFF_IF          ;;
        CPL C                         ;;  ;D
        MOV F0,C                      ;;
        MOV C,FL_PS_INHIB_EF          ;;
        CPL C                         ;;
        ORL C,F0                      ;;
        ORL C,PULSING_ENABLED_OF      ;;
        CPL C                         ;;
        ANL C,ABLE_CF                 ;;
        JC $+4                        ;;
        SETB PULSE_TRIG_OF            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOCAL_CONTROL:                        ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        MOV LOCAL_CONTROL_OF,C        ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WG_SW_CTLEN:                          ;;
        MOV C,LOAD_ANT_SEL_IF         ;;
        CPL C                         ;;
        MOV F0,C                      ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        ANL C,F0                      ;;
        ORL C,LOCAL_CTL_IF            ;;
        MOV WG_SW_CTLEN_OF,C          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BIAS_ON:                              ;;
        MOV C,TWT1_FB_ON_EF           ;;
        ANL C,TWT2_FB_ON_EF           ;;
        MOV BIAS_ON_CF,C              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
KEEP_ALIVE_MODE:                      ;;
        MOV C,NORMAL_MODE_IF          ;;
        CPL C                         ;;
        MOV F0,C                      ;;
        MOV C,STDBY_MODE_IF           ;;
        CPL C                         ;;
        ORL C,F0                      ;;
        CPL C                         ;;
        MOV F0,C  ;<<F                ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        ANL C,F0                      ;;
        MOV F0,C                      ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LOCAL_CTL_IF            ;;
        ANL C,BIAS_ON_CF              ;;
        MOV F1,C                      ;;
        MOV C,LOCAL_CTL_IF            ;;
        CPL C                         ;;
        MOV F2,C                      ;;
        MOV C,KEEP_ALIVE_IF           ;;
        CPL C                         ;;
        ANL C,BIAS_ON_CF              ;;
        ANL C,F2                      ;;
        ORL C,F1                      ;;
        CALL TIMER_U22                ;;
        MOV F3,C                      ;;
        ANL C,F0                      ;;
        CPL C                         ;;
        MOV KEEP_ALIVE_MODE_OF,C      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FL_HV_INHIB                            ;;
        JNB FL_HV_INHIB_EF,FL_HV_INHIB1;;
        SETB FL_HV_INHIB_PF            ;;
        JMP FL_HV_INHIB2               ;;
FL_HV_INHIB1:                          ;;
        JNB FL_HV_INHIB_PF,FL_HV_INHIB2;;
        CLR FL_HV_INHIB_PF             ;;
        SETB FL_HV_INHIB_CF            ;;
FL_HV_INHIB2:                          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIMEOUT:                                ;;
        MOV C,LOCAL_CTL_IF              ;;
        CPL C                           ;;
        MOV F0,C                        ;;
        MOV C,STDBY_MODE_IF             ;;
        CPL C                           ;;
        ANL C,BIAS_ON_CF                ;;
        ANL C,F0                        ;;
        MOV F0,C                        ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LOCAL_CTL_IF              ;;
        ANL C,BIAS_ON_CF                ;;
        ORL C,F0                        ;;
        CALL TIMER_U23                  ;;
        ANL C,F3                        ;;
        ANL C,BIAS_ON_CF                ;;
        MOV TIMEOUT_CF,C                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;






;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LL_TF_RST_IF              ;;
        CPL C                           ;;
        ANL C,LOCAL_CTL_IF              ;;
        MOV F0,C                        ;;
                                        ;;
        MOV C,LOCAL_CTL_IF              ;;
        CPL C                           ;;
        ANL C,REMOTE_F_RST_IF           ;;
        ORL C,F0                        ;;
        MOV F1,C                        ;;
;        ANL C,ABLE_CF                   ;;2011,11,3 ADD
        MOV RST_CF,C                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CPL C                           ;;
        MOV FAULT_RESET_OF,C            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,F1                        ;;
        ANL C,PSP5ISO_IF                ;;
        ANL C,ABLE_CF                   ;;
        JC $+4                          ;;
        CLR FL_HV_INHIB_CF   ;<<<<<<<G  ;;
        MOV F3,C                        ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CROWBAR_FIRED:                              ;;
        JB F3,$+5                           ;;RESET
        SETB CROWBAR_FIRED_OF               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,LVPS_RECT_EN_OF               ;;
        CPL C                               ;;
        CALL TIMER_U25                      ;;
        JC HVHV                             ;;
        CLR ABLE_CF                         ;;
        JMP HVHV1                           ;;
HVHV:                                       ;;
        JB ABLE_CF,HVHV0                    ;;
        MOV PUSHIN_BUF,#9EH                 ;;POWER ON RESET
        MOV PUSHIN_CNT,#0                   ;;
HVHV0:                                      ;;
        SETB ABLE_CF                        ;;
HVHV1:                                      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,CVP5_IF                       ;;
        CALL TIMER_U24                      ;;
        MOV CVABLE_CF,C                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BATTLE_SHORT:                               ;;
        MOV C,BATTLE_SHORT_IF               ;;
        MOV BATTLE_SHORT_OF,C               ;;
        CPL C                               ;;
        MOV BS_CF,C                         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EX_ION_I:                                   ;;
        MOV C,EX_ION_CURR1_IF               ;;
        ORL C,EX_ION_CURR2_IF               ;;
        CPL C                               ;;
        MOV F5,C                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR EX_ION_I_OF
        JNC $+4
        SETB EX_ION_I_OF
        JMP E_PRG
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JC EX_ION_I1                       ;;
        CLR EX_ION_I_OF                     ;;
        JMP EX_ION_I2                       ;;
EX_ION_I1:                                  ;;
        NOP
EX_ION_I2:                                  ;;
        JNB RST_CF,$+5                      ;;
        SETB EX_ION_I_OF                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
E_PRG:                                      ;;
        MOV C,FL_HV_LOW_EF                  ;;
        ANL C,FL_HV_HIGH_EF                 ;;
        ORL C,BS_CF                         ;;
        MOV F1,C                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,MW_COMP_IF                    ;;
        ORL C,WG_PRESS_IF                   ;;
        CPL C                               ;;
        MOV F0,C                            ;;
        ORL C,BS_CF                         ;;
        MOV F2,C                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV C,EXTRA1_IF                     ;;
        ORL C,EXTRA2_IF                     ;;
        CPL C                               ;;
        MOV F3,C                            ;;
        ORL C,BS_CF                         ;;
        MOV F4,C                            ;;
        ANL C,F1                            ;;
        ANL C,F2                            ;;
        MOV E_CF,C                          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
COOL_SYS_NM:                                ;;
        MOV C,HVPS_IF                       ;;
        ORL C,HVPS_CAB_IF                   ;;
;;      ORL C,BEAM_BOOSTER_IF               ;;<<<<<<<<<<
        CPL C                               ;;
        MOV F1,C     <BUF                   ;;
        ANL C,F0                            ;;
        ANL C,F3                            ;;
        MOV F3,C                            ;;
                                            ;;
        MOV C,TWT_1_IF                      ;;
        ORL C,TWT_2_IF                      ;;
        ORL C,FPA_CAB_IF                    ;;
        ORL C,TWT1_IF                       ;;
        ORL C,TWT2_IF                       ;;
        ORL C,EXTRA_IF                      ;;
        ORL C,WATER_TEMP_IF                 ;;
;       ORL C,AIR_TEMP0_IF                  ;;;<<<<<<
        ORL C,AIR_TEMP1_IF                  ;;
        ORL C,AIR_TEMP2_IF                  ;;
;       ORL C,BEAM_BOOSTER_IF               ;;
        CPL C                               ;;
        MOV F2,C                            ;;
        ANL C,F3                            ;;
        CPL C                               ;;
        MOV COOL_SYS_NM_OF,C                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FIL_BIAS:                                   ;;
        MOV C,F2                            ;;
        ORL C,BS_CF                         ;;
        MOV F3,C                            ;;
        ANL C,F4                            ;;
        CPL C                               ;;
        MOV FIL_BIAS_EN_OF,C                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
A_PRG:                                      ;;
        MOV C,BS_CF                         ;;
        ORL C,F5                            ;;
        MOV F5,C                            ;;
        MOV C,F1                            ;;
        ORL C,BS_CF                         ;;
        ANL C,F4                            ;;
        ANL C,F5                            ;;
        ANL C,F3                            ;;
        MOV A_CF,C                          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ORS_CLS:                                    ;;
        MOV C,DOOR1_IF                      ;;CLOSE LOW
        ORL C,DOOR2_IF                      ;;
        ORL C,DOOR3_IF                      ;;
        ORL C,DOOR4_IF                      ;;
        MOV ORS_CLS_OF,C                    ;;
        CPL C                               ;;
        MOV F0,C                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB RMT_BATTLE_IF,$+5               ;;<<2005,07,14
        CLR ORS_CLS_OF                      ;;<<
        JNB RMT_BATTLE_IF,$+5               ;;<<
        SETB F0                             ;;<<
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
HV_READY:                                   ;;
        MOV C,ION_1_NORM_IF                 ;;
        ORL C,ION_2_NORM_IF                 ;;
        ORL C,CROWBAR_RDY_IF                ;;
;        ORL C,AIR_TEMP0_IF                  ;;<<20180326
;        ORL C,BEAM_BOOSTER_IF               ;;<<20180326
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB RADIATION_EF,HV_READY1           ;;
        ORL C,P15V_PS_NORM_EF               ;;
        ORL C,N15V_PS_NORM_EF               ;;
        ORL C,P5V_PS_NORM_EF                ;;
        ORL C,P25V_PS_NORM_EF               ;;
        JB TUBE2_F,HV_READY1                ;;
        ORL C,P15A_IF                       ;;
        ORL C,P5A_IF                        ;;
        ORL C,N15A_IF                       ;;
        ORL C,P25A_IF                       ;;
HV_READY1:                                  ;;
        CPL C                               ;;
        MOV F1,C                            ;;
        ORL C,BS_CF                         ;;
        MOV F2,C                            ;;
                                            ;;
        MOV C,SOL1_CURR_NORM_IF             ;;
        CPL C                               ;;
        MOV F3,C                            ;;
        MOV C,SOL2_CURR_NORM_IF             ;;
        CPL C                               ;;
        ANL C,F3                            ;;
        ANL C,TWT2_FB_ON_EF                 ;;
        ANL C,TWT1_FB_ON_EF                 ;;
        MOV F4,C                            ;;
        ANL C,F0                            ;;
        ANL C,F2                            ;;
        MOV F0,C                            ;;
        MOV C,TIMEOUT_CF                    ;;
        ORL C,BS_CF                         ;;
        ANL C,A_CF                          ;;
        ANL C,F0                            ;;
        MOV F0,C                            ;;
        CPL C                               ;;
        MOV HV_READY_OF,C                   ;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
STANDBY:                                    ;;
        MOV C,NORMAL_MODE_OF                ;;
        ANL C,F0                            ;;
        CPL C                               ;;
        MOV STANDBY_OF,C                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
POWER_ON:                                   ;;
        MOV C,P25A_IF                       ;;
        MOV POWER_ON_OF,C                   ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;




;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
SUB_SYS_NORM:                               ;;
        MOV C,P15V_PS_NORM_EF               ;;
        ORL C,N15V_PS_NORM_EF               ;;
        ORL C,P5V_PS_NORM_EF                ;;
        ORL C,P25V_PS_NORM_EF               ;;
        ORL C,N15A_IF                       ;;DS21 -15A(GRID_DRIVE_PS1_NORM_IF
        ORL C,GRID_DRIVE_PS2_NORM_IF        ;;
        ORL C,P5A_IF                        ;;DS23  +5A(BEAM_REG_1_IF)
        ORL C,BEAM_REG_2_IF                 ;;
        ORL C,P25A_IF                       ;;DS25  +25A(SUB_SYSNORM0_IF)
        ORL C,P15A_IF                       ;;DS26  +15A(SUB_SYSNORM1_IF)
        CPL C                               ;;
        ANL C,F1                            ;;
        ANL C,F4                            ;;
        CPL C                               ;;
        MOV SUB_SYS_NORM_OF,C               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
START_UP:                                   ;;
        MOV C,HV_ENABLE_OF                  ;;
        CPL C                               ;;
        CALL TIMER_U27                      ;;
        MOV START_UP_OF,C                   ;;
        CPL C                               ;;
        MOV FL_ENABLE_OF,C                  ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RAD_ON:                                     ;;
        MOV C,RADIATION_EF                  ;;
        MOV RAD_ON_OF,C                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FAULT:                                      ;;
;       MOV C,P5V_F                         ;;
        SETB C
        CPL C                               ;;
        ANL C,FAULT_EF                      ;;
        MOV F0,C                            ;;
        MOV C,FAULT_EF                      ;;
        CPL C                               ;;
;       ANL C,P5V_F                         ;;
        ORL C,F0                            ;;
        MOV FAULT_OF,C                      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_POS:                                   ;;
        MOV C,WG_SW_L_POS_IF                ;;
        CPL C                               ;;
        ANL C,WG_SW_A_POS_IF                ;;
        MOV F0,C                            ;;
        MOV C,WG_SW_A_POS_IF                ;;
        CPL C                               ;;
        ANL C,WG_SW_L_POS_IF                ;;
        ORL C,F0                            ;;
        MOV F0,C                            ;;
        ANL C,WG_SW_A_POS_IF                ;;
        CPL C                               ;;
        MOV LOAD_POS_OF,C                   ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EXT_INT_CLS:                                ;;
        MOV C,EX_RAD_INTK1_IF               ;;
        ORL C,EX_RAD_INTK2_IF               ;;
        MOV EXT_INT_CLS_OF,C                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;OK;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PULSING_ENABLED:                            ;;
        CPL C                               ;;
        ORL C,BS_CF                         ;;
        MOV F1,C                            ;;
        MOV C,PULSE_ENABLED_IF              ;;
;;      JB LOCAL_CONTROL_OF,LLKKJ           ;;
        CLR C                               ;;
LLKKJ:                                      ;;
        CPL C                               ;;
        ORL C,BS_CF                         ;;
        ANL C,F1                            ;;
        ANL C,F0                            ;;
        ANL C,E_CF                          ;;
        CPL C                               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JB LOCAL_CTL_IF,LOCAL_BY            ;;LOCAL=1
        MOV F0,C                            ;;<<2005,07,14
        MOV A,PULSE_ENABLE_CNT              ;;<<
        CLR C                               ;;<<
	SUBB A,#5                           ;;<<
        JNC $+4                             ;;<<
        SETB F0                             ;;<<
        MOV C,F0                            ;;<<
LOCAL_BY:
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV PULSING_ENABLED_OF,C            ;;
        MOV NORMAL_MODE_OF,C                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR     ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,OUT0_ADR          ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV OUT0_ADR,A          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+1*2 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;

        MOV A,OUT1_ADR          ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV OUT1_ADR,A          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#MASK_ADDR+2*2 ;;
        CALL MASK_PRG           ;;
        JZ $+4                  ;;
        SETB SMOD_F             ;;
        MOV A,OUT2_ADR          ;;
        XRL A,R3                ;;
        ANL A,R1                ;;
        ORL A,R0                ;;
        MOV OUT2_ADR,A          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIMER_U23:                                  ;;
        MOV R2,#0                           ;;
        JMP TIMER_PRG                       ;;
TIMER_U22:                                  ;;
        MOV R2,#1                           ;;
        JMP TIMER_PRG                       ;;
TIMER_U24:                                  ;;
        MOV R2,#2                           ;;
        JMP TIMER_PRG                       ;;
TIMER_U25:                                  ;;
        MOV R2,#3                           ;;
        JMP TIMER_PRG                       ;;
TIMER_U27:                                  ;;
        MOV R2,#4                           ;;
        JMP TIMER_PRG                       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIMER_HV:                                  ;;
        MOV R2,#5                           ;;
        JMP TIMER_PRG                       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIMER_PRG:                                  ;;
        MOV BUF_F,C                         ;;
        MOV A,R2                            ;;
        MOV B,#2                            ;;
        MUL AB                              ;;
        ADD A,#TIMER0L                      ;;
        MOV R0,A                            ;;
        JB BUF_F,TIMER_PRG1                 ;;
        CLR A                               ;;
        MOV @R0,A                           ;;
        INC R0                              ;;
        MOV @R0,A                           ;;
        CLR C                               ;;
        RET                                 ;;
TIMER_PRG1:                                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,@R0                           ;;
        MOV R4,A                            ;;
        INC R0                              ;;
        MOV A,@R0                           ;;
        MOV R5,A                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R2                            ;;
        CALL BIT_TRANS                      ;;
        MOV B,A                             ;;
        ANL A,TFLAG                         ;;
        JZ $+4                              ;;
        MOV A,#1                            ;;
        ADD A,R4                            ;;
        MOV R4,A                            ;;
        CLR A                               ;;
        ADDC A,R5                           ;;
        MOV R5,A                            ;;
        MOV A,B                             ;;
        XRL A,#255                          ;;
        ANL A,TFLAG                         ;;
        MOV TFLAG,A                         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R2                            ;;
        MOV B,#2                            ;;
        MUL AB                              ;;
        MOV DPTR,#TIMER_SET_ADDR            ;;
        CALL ADDDPTR                        ;;
        MOVX A,@DPTR                        ;;
        MOV R1,A                            ;;
        INC DPTR                            ;;
        MOVX A,@DPTR                        ;;
        MOV R2,A                            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR C                               ;;
        MOV A,R4                            ;;
        SUBB A,R1                           ;;
        MOV A,R5                            ;;
        SUBB A,R2                           ;;
        JNC TIMER_PRG2                      ;;
        DEC R0                              ;;
        MOV A,R4                            ;;
        MOV @R0,A                           ;;
        INC R0                              ;;
        MOV A,R5                            ;;
        MOV @R0,A                           ;;
        CLR C                               ;;
        RET                                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIMER_PRG2:                                 ;;
        MOV A,R4                            ;;
        XRL A,R1                            ;;
        JNZ TIMER_PRG3                      ;;
        MOV A,R5                            ;;
        XRL A,R2                            ;;
        JNZ TIMER_PRG3                      ;;
        DEC R0                              ;;
        MOV A,R4                            ;;
        MOV @R0,A                           ;;
        INC R0                              ;;
        MOV A,R5                            ;;
        MOV @R0,A                           ;;
TIMER_PRG3:                                 ;;
        SETB C                              ;;
        RET                                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;






ADDDPTR:
       ADD A,DPL
       MOV DPL,A
       CLR A
       ADDC A,DPH
       MOV DPH,A
       RET

ADFILT:
        MOV A,AD_CNT
        CLR C
        SUBB A,#16
        JC ADFILT0
        CALL INPUTADB
        CALL INPUTADB
        MOV ADBUF0,R2
        MOV ADBUF1,R3
        CALL INPUTADB
        MOV ADBUF2,R2
        MOV ADBUF3,R3
        CALL INPUTADB
        MOV ADBUF4,R2
        MOV ADBUF5,R3
        CALL INPUTADB
        MOV ADBUF6,R2
        MOV ADBUF7,R3
        JMP ADFILT00
ADFILT0:
        CALL INPUTADA
        CALL INPUTADA
        MOV ADBUF0,R2
        MOV ADBUF1,R3
        CALL INPUTADA
        MOV ADBUF2,R2
        MOV ADBUF3,R3
        CALL INPUTADA
        MOV ADBUF4,R2
        MOV ADBUF5,R3
        CALL INPUTADA
        MOV ADBUF6,R2
        MOV ADBUF7,R3
ADFILT00:
        CLR C
        MOV A,ADBUF2
        SUBB A,ADBUF0
        MOV A,ADBUF3
        SUBB A,ADBUF1
        JNC ADFILT1
        MOV A,ADBUF0
        XCH A,ADBUF2
        XCH A,ADBUF0
        MOV A,ADBUF1
        XCH A,ADBUF3
        XCH A,ADBUF1
ADFILT1:
        CLR C
        MOV A,ADBUF4
        SUBB A,ADBUF2
        MOV A,ADBUF5
        SUBB A,ADBUF3
        JNC ADFILT2
        MOV A,ADBUF2
        XCH A,ADBUF4
        XCH A,ADBUF2
        MOV A,ADBUF3
        XCH A,ADBUF5
        XCH A,ADBUF3
ADFILT2:
        CLR C
        MOV A,ADBUF6
        SUBB A,ADBUF4
        MOV A,ADBUF7
        SUBB A,ADBUF5
        JNC ADFILT3
        MOV A,ADBUF4
        XCH A,ADBUF6
        XCH A,ADBUF4
        MOV A,ADBUF5
        XCH A,ADBUF7
        XCH A,ADBUF5
ADFILT3:
        CLR C
        MOV A,ADBUF4
        SUBB A,ADBUF2
        MOV A,ADBUF5
        SUBB A,ADBUF3
        JNC ADFILT4
        MOV A,ADBUF2
        XCH A,ADBUF4
        XCH A,ADBUF2
        MOV A,ADBUF3
        XCH A,ADBUF5
        XCH A,ADBUF3
ADFILT4:
        CLR C
        MOV A,ADBUF2
        SUBB A,ADBUF0
        MOV A,ADBUF3
        SUBB A,ADBUF1
        JNC ADFILT5
        MOV A,ADBUF0
        XCH A,ADBUF2
        XCH A,ADBUF0
        MOV A,ADBUF1
        XCH A,ADBUF3
        XCH A,ADBUF1
ADFILT5:
        MOV A,ADBUF2
        ADD A,ADBUF4
        MOV R2,A
        MOV A,ADBUF3
        ADDC A,ADBUF5
        MOV R3,A
        CLR C
        MOV A,R3
        RRC A
        MOV R3,A
        MOV A,R2
        RRC A
        MOV R2,A


        RET





INPUTADA:
        CLR RC574
        CLR A0574
        CLR ADACS
        NOP
        NOP
        SETB ADCE
        NOP
        NOP
        SETB ADACS
        NOP
        NOP
        CLR ADCE
        PUSH 7
        MOV R7,#100
        DJNZ R7,$
        POP 7

        SETB RC574
        NOP
        NOP
        CLR A0574
        NOP
        NOP
        CLR ADACS
        NOP
        NOP
        SETB ADCE
        NOP
        NOP
        MOV A,P0
        NOP
        NOP
        NOP
        CLR ADCE
        NOP
        NOP
        SETB ADACS
        SWAP A
        PUSH A
        ANL A,#0FH
        MOV R3,A
        POP A
        ANL A,#11110000B
        MOV R2,A

        SETB A0574
        NOP
        NOP
        CLR ADACS
        NOP
        NOP
        SETB ADCE
        MOV A,P0
        NOP
        NOP
        CLR ADCE
        NOP
        NOP
        SETB ADACS
        SWAP A
        ANL A,#00001111B
        ORL A,R2
        MOV R2,A
        RET


INPUTADB:
;;      MOV P2,#>ADBS1_ADDR
        CLR RC574
        CLR A0574
        CLR ADBCS
        NOP
        NOP
        SETB ADCE
        NOP
        NOP
        SETB ADBCS
        NOP
        NOP
        CLR ADCE
        PUSH 7
        MOV R7,#100
        DJNZ R7,$
        POP 7

        SETB RC574
        NOP
        NOP
        CLR A0574
        NOP
        NOP
        CLR ADBCS
        NOP
        NOP
        SETB ADCE
        NOP
        NOP
        MOV A,P0
        CLR ADCE
        NOP
        NOP
        SETB ADBCS
        SWAP A
        PUSH A
        ANL A,#0FH
        MOV R3,A
        POP A
        ANL A,#11110000B
        MOV R2,A

        SETB A0574
        NOP
        NOP
        CLR ADBCS
        NOP
        NOP
        SETB ADCE
        NOP
        NOP
        MOV A,P0
        CLR ADCE
        NOP
        SETB ADBCS
        SWAP A
        ANL A,#00001111B
        ORL A,R2
        MOV R2,A
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_RS232:                     ;;
        CLR TR1                 ;;
        MOV TMOD,#00100001B     ;;
        MOV TH1,#0FDH           ;;
        CLR RI                  ;;
        CLR TI                  ;;
        SETB TR1                ;;
        MOV A,#00H              ;;
        ORL PCON,A              ;;
        MOV SCON,#11010000B     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

NOPP2:
        NOP
        RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG:                      ;;
        CLR BUF_F               ;;
        JB RI,$+4               ;;
        RET                     ;;
        CLR RI                  ;;
        MOV A,SBUF              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CJNE A,#38H,RX232_PRG1  ;;
        MOV TX232_MOD2,#0       ;;
        MOV A,#00000010b        ;; WAIT TX TO RECEIVE DATA
        ORL FLAGX,A             ;;
        RET                     ;;
RX232_PRG1:                     ;;
        CJNE A,#49H,RX232_PRG1A ;;
        MOV TX232_MOD2,#1       ;;
        RET                     ;;
RX232_PRG1A:                    ;;
        CJNE A,#5AH,RX232_PRG2  ;;
        SETB BUF_F              ;;TEST
        RET                     ;;
RX232_PRG2:                     ;;
        CJNE A,#78H,RX232_PRG3  ;;
        LJMP RXSET              ;;
        RET                     ;;
RX232_PRG3:                     ;;
        CJNE A,#9BH,RX232_PRG4  ;;
        LJMP MASKSET            ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG4:                     ;;
        CJNE A,#0A1H,RX232_PRG5 ;;
        MOV TX232_MOD2,#2       ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG5:                     ;;
        CJNE A,#0B2H,RX232_PRG6 ;;
        MOV TX232_MOD2,#3       ;;
        RET                     ;;
RX232_PRG6:                     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;









;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MASKSET:                        ;;
        CALL RXDATA             ;;
        JC $+3                  ;;
        RET                     ;;
        MOV B,SBUF              ;;
        CALL RXDATA             ;;
        JC $+3                  ;;
        RET                     ;;
        MOV RXB3,SBUF           ;;
        MOV RXB2,B              ;;
        CALL MASK_SAVE          ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;







;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXSET:                          ;;
        MOV CHKSUM0,#0          ;;
        MOV CHKSUM1,#0          ;;
        MOV DPTR,#RXBUF_ADDR    ;;
        MOV R7,#0               ;;
RXSET1:                         ;;
        CALL RXDATA             ;;
        JC $+3                  ;;
        RET                     ;;
        MOV A,SBUF              ;;
        MOVX @DPTR,A            ;;
        INC DPTR                ;;
        CALL ADD_CHKSUM         ;;
        INC R7                  ;;
        MOV A,R7                ;;
        XRL A,#90               ;;
        JNZ RXSET1              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL RXDATA             ;;
        JC $+3                  ;;
        RET                     ;;
        MOV R2,SBUF             ;;
        CALL RXDATA             ;;
        JC $+3                  ;;
        RET                     ;;
        MOV R3,SBUF             ;;
        MOV A,R2                ;;
        XRL A,CHKSUM0           ;;
        JNZ RXERR               ;;
        MOV A,R3                ;;
        XRL A,CHKSUM1           ;;
        JNZ RXERR               ;;
        SETB C                  ;;
        MOV R7,#0               ;;
RXSET2:                         ;;
        MOV DPTR,#RXBUF_ADDR    ;;
        MOV A,R7                ;;
        CALL ADDDPTR            ;;
        MOVX A,@DPTR            ;;
        MOV B,A                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#ADSET_ADDR    ;;
        MOV A,R7                ;;
        CALL ADDDPTR            ;;
        MOV A,B                 ;;
        MOVX @DPTR,A            ;;
        INC R7                  ;;
        MOV A,R7                ;;
        XRL A,#90               ;;
        JNZ RXSET2              ;;
        CALL SAVE_SET           ;;
        CALL LOAD_SET           ;;
        MOV TX232_MOD2,#2       ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXERR:
        CLR C
        RET









;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXDATA:                         ;;
        MOV RXTIME0,#0          ;;
        MOV RXTIME1,#0          ;;
RXDATA0:                        ;;
        JB RI,RXDATA1           ;;
        MOV A,#1                ;;
        ADD A,RXTIME0           ;;
        MOV RXTIME0,A           ;;
        CLR A                   ;;
        ADD A,RXTIME1           ;;
        MOV RXTIME1,A           ;;
        CLR C                   ;;
        MOV A,RXTIME1           ;;
        SUBB A,#100             ;;
        JC RXDATA0              ;;
        CLR C                   ;;
        RET                     ;;
RXDATA1:                        ;;
        CLR RI                  ;;
        SETB C                  ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_PRG:                      ;;
        MOV C,P                 ;;
        MOV TB8,C               ;;
        MOV SBUF,A              ;;
        JNB TI,$                ;;
        CLR TI                  ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKRAM:                                 ;;
        MOV DPTR,#0                     ;;
CHKRAM1:                                ;;
        MOV A,DPL                       ;;
        ADD A,DPH                       ;;
        MOVX @DPTR,A                    ;;
        INC DPTR                        ;;
        MOV A,DPH                       ;;
        XRL A,#80H                      ;;
        JNZ CHKRAM1                     ;;
        MOV DPTR,#0                     ;;
CHKRAM2:                                ;;
        MOV A,DPL                       ;;
        ADD A,DPH                       ;;
        MOV B,A                         ;;
        MOVX A,@DPTR                    ;;
        XRL A,B                         ;;
        JNZ CHKRAM_ERR                  ;;
        INC DPTR                        ;;
        MOV A,DPH                       ;;
        XRL A,#80H                      ;;
        JNZ CHKRAM2                     ;;
        SETB C                          ;;
        RET                             ;;
CHKRAM_ERR:                             ;;
        CLR C                           ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

BIT_TRANS:
        INC A
        MOVC A,@A+PC
        RET
        DB 00000001B
        DB 00000010B
        DB 00000100B
        DB 00001000B
        DB 00010000B
        DB 00100000B
        DB 01000000B
        DB 10000000B












;;;;;;;;;;;;;;;;;;;;;;;;;;
DLYMS:                  ;;
        MOV A,#1        ;;
DLYMX:                  ;;
        PUSH 6          ;;
        PUSH 7          ;;
        MOV R6,A        ;;
DLY1:                   ;;
        MOV R7,#250     ;;
DLY2:                   ;;
        NOP             ;;
        NOP             ;;
        ;*****************
        NOP             ;;<M24
        NOP             ;;<M24
        NOP             ;;<M24
        NOP             ;;<M24
        ;*****************;
        DJNZ R7,DLY2    ;;
        DJNZ R6,DLY1    ;;
        POP 7           ;;
        POP 6           ;;
        RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;




;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLY01S:                   ;;
        MOV R7,#1         ;;
        JMP DLY01X_0      ;;
DLY01X:                   ;;
        JZ DLY01X_RET     ;;
        MOV R7,A          ;;
DLY01X_0:                 ;;
        MOV R6,#200       ;;
DLY01X_1:                 ;;
        MOV R5,#250       ;;
DLY01X_2                  ;;
        DJNZ R5,DLY01X_2  ;;
        DJNZ R6,DLY01X_1  ;;
        DJNZ R7,DLY01X_0  ;;
DLY01X_RET:               ;;
        RET               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTART:                        ;;
       SETB     EESDA          ;;
       CLR      EESCL          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESDA          ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;6
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTOP:                         ;;
       CLR      EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       SETB     EESDA          ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT1:                       ;;
       SETB     EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT0:                       ;;
       CLR      EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;75
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EETX:                          ;;
       MOV R3,#8               ;;
EETXLP:                        ;;
       CLR     EESDA           ;;
       MOV A,R2                ;;
       JNB ACC.7,$+5           ;;
       SETB     EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       MOV A,R2                ;;
       RL A                    ;;
       MOV R2,A                ;;
       DJNZ R3,EETXLP         ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERX:                          ;;
       MOV R3,#8               ;;
       MOV R2,#0               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERXLP:                        ;;
       SETB EESDA              ;;
       NOP                     ;;
       NOP                     ;;
       SETB     EESCL          ;;
       MOV A,R2                ;;
       RL A                    ;;
       JNB EESDA,$+5           ;;
       SETB ACC.0              ;;
       MOV R2,A                ;;
       CLR      EESCL          ;;
       DJNZ R3,EERXLP          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;




;USE R2,R3
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WBYTE:                         ;;
       PUSH A                  ;;
       CLR EESWP               ;;
       MOV R3,#100             ;;
       DJNZ R3,$               ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL BSTART             ;;
       MOV R2,#10100000B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR1           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR0           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       POP A                   ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       CALL BSTOP              ;;
       MOV R3,#150             ;;
WBYTE1:                        ;;
       MOV R2,#250             ;;
       DJNZ R2,$               ;;
       DJNZ R3,WBYTE1          ;;
       INC EEADR0              ;;
       MOV A,EEADR0            ;;
       JNZ $+4                 ;;
       INC EEADR1              ;;
       SETB EESWP              ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RBYTE:                         ;;
       CALL BSTART             ;;
       MOV R2,#10100000B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR1           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR0           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL BSTART             ;;
       MOV R2,#10100001B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL EERX               ;;
       CALL BITOUT1            ;;
       CALL BSTOP              ;;
       INC EEADR0              ;;
       MOV A,EEADR0            ;;
       JNZ $+4                 ;;
       INC EEADR1              ;;
       MOV A,R2                ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

OUTALL:
        MOV DPTR,#OUT0_ADDR
        MOVX @DPTR,A
        MOV DPTR,#OUT1_ADDR
        MOVX @DPTR,A
        MOV DPTR,#OUT2_ADDR
        MOVX @DPTR,A
        MOV DPTR,#OUT3_ADDR
        MOVX @DPTR,A
        MOV DPTR,#OUT4_ADDR
        MOVX @DPTR,A
        MOV DPTR,#OUT5_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT0_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT1_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT2_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT3_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT4_ADDR
        MOVX @DPTR,A
        MOV DPTR,#LOUT5_ADDR
        MOVX @DPTR,A
        MOV DPTR,#COUT0_ADDR
        MOVX @DPTR,A
        RET

ROTOUT:
        MOV R3,#8
        MOV R4,#080H
ROTOUT1:
        CALL RX232_PRG
        JNB BUF_F,ROTOUT2
        POP A
        POP A
        JMP TEST_PRG3
ROTOUT2:
        MOV A,#15
        CALL DLY01X
        MOV A,R4
        RL A
        MOV R4,A
        MOVX @DPTR,A
        DJNZ R3,ROTOUT1
        MOV A,#15
        CALL DLY01X
        CLR A
        MOVX @DPTR,A
        RET



OUTPRG_TEST:
        MOV DPTR,#OUT0_ADDR
	MOV A,TESTOUT0
        MOVX @DPTR,A
        MOV DPTR,#OUT1_ADDR
	MOV A,TESTOUT1
        MOVX @DPTR,A
        MOV DPTR,#OUT2_ADDR
	MOV A,TESTOUT2
        MOVX @DPTR,A
        MOV DPTR,#OUT3_ADDR
	MOV A,TESTOUT3
        MOVX @DPTR,A
        MOV DPTR,#OUT4_ADDR
	MOV A,TESTOUT4
        MOVX @DPTR,A
        MOV DPTR,#OUT5_ADDR
	MOV A,TESTOUT5
        MOVX @DPTR,A
        MOV DPTR,#LOUT0_ADDR
	MOV A,TESTOUT6
        MOVX @DPTR,A
        MOV DPTR,#LOUT1_ADDR
	MOV A,TESTOUT7
        MOVX @DPTR,A
        MOV DPTR,#LOUT2_ADDR
	MOV A,TESTOUT8
        MOVX @DPTR,A
        MOV DPTR,#LOUT3_ADDR
	MOV A,TESTOUT9
        MOVX @DPTR,A
        MOV DPTR,#LOUT4_ADDR
	MOV A,TESTOUT10
        MOVX @DPTR,A
        MOV DPTR,#LOUT5_ADDR
	MOV A,TESTOUT11
        MOVX @DPTR,A
        MOV DPTR,#COUT0_ADDR
	MOV A,TESTOUT12
        MOVX @DPTR,A
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FACPRG:				            ;;
	CLR A				    ;;		
	MOV TESTOUT0,A    	   	    ;;	
	MOV TESTOUT1,A    	   	    ;;	
	MOV TESTOUT2,A    	   	    ;;	
	MOV TESTOUT3,A    	   	    ;;	
	MOV TESTOUT4,A    	   	    ;;	
	MOV TESTOUT5,A    	   	    ;;	
	MOV TESTOUT6,A    	   	    ;;	
	MOV TESTOUT7,A    	   	    ;;	
	MOV TESTOUT8,A    	   	    ;;	
	MOV TESTOUT9,A    	   	    ;;	
	MOV TESTOUT10,A    	   	    ;;	
	MOV TESTOUT11,A    	   	    ;;	
	MOV TESTOUT12,A    	   	    ;;	
	CALL OUTPRG_TEST		    ;;	
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FACPRG1:				    ;;	
        CLR LED 	                    ;;
        CALL CHKSAVE                        ;;
        JB FAC_F,$+6		   	    ;;		
        LJMP START_FAC			    ;;
        CALL TXDATA                         ;;
        CLR  SMOD_F                         ;;
        CALL LOAD_ADA                       ;;
        SETB JA1                            ;;
        CALL LOAD_INPUT_TEST                ;;
        CALL OUTPRG_TEST                    ;;
        CALL RX232_PRG                      ;;
        CALL TX232                          ;;
        CALL TX232MOD_PRG                   ;;
        JMP FACPRG1                         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



TEST_PRG:
        MOV A,#0
        MOV R4,A
TEST_PRG1:
        CALL RX232_PRG
        JNB BUF_F,$+6
        LJMP TEST_PRG2
        MOV A,R4
        XRL A,#255
        MOV R4,A
        CALL OUTALL
        MOV A,#10
        CALL DLY01X
        JMP TEST_PRG1


TEST_PRG2:
        MOV A,#0
        CALL OUTALL
TEST_PRG2A:
        MOV DPTR,#OUT0_ADDR
        CALL ROTOUT
        MOV DPTR,#OUT1_ADDR
        CALL ROTOUT
        MOV DPTR,#OUT2_ADDR
        CALL ROTOUT
        MOV DPTR,#OUT3_ADDR
        CALL ROTOUT
        MOV DPTR,#OUT4_ADDR
        CALL ROTOUT
        MOV DPTR,#OUT5_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT0_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT1_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT2_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT3_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT4_ADDR
        CALL ROTOUT
        MOV DPTR,#LOUT5_ADDR
        CALL ROTOUT
        MOV DPTR,#COUT0_ADDR
        CALL ROTOUT
        JMP TEST_PRG2A


TEST_PRG3:
        CALL RX232_PRG
        JNB BUF_F,$+6
        LJMP START_FAC			    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP0_ADDR     ;;
        MOVX A,@DPTR            ;;
        MOV DPTR,#OUT0_ADDR     ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP1_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#01111110B        ;;
        MOV DPTR,#OUT1_ADDR     ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP2_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#255              ;;
        MOV DPTR,#LOUT0_ADDR    ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP3_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#255              ;;
        MOV DPTR,#LOUT1_ADDR    ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP4_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#255              ;;
        MOV DPTR,#LOUT2_ADDR    ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP5_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#255              ;;
        MOV DPTR,#LOUT3_ADDR    ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP6_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#255              ;;
        MOV DPTR,#LOUT4_ADDR    ;;
        MOVX @DPTR,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#INP7_ADDR     ;;
        MOVX A,@DPTR            ;;
        XRL A,#01111111B        ;;
        MOV DPTR,#LOUT5_ADDR    ;;
        MOVX @DPTR,A            ;;
        JMP TEST_PRG3           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

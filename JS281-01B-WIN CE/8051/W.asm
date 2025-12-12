;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;EADR ALSO MAIN SRAMADR
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PRG_00A_ADDR    EQU     5812H           ;<- 18 FOR RANDOMPUS
PRG_00B_ADDR    EQU     5813H
PRG_01A_ADDR    EQU     5814H
PRG_01B_ADDR    EQU     5815H
PRG_02A_ADDR    EQU     5816H
PRG_02B_ADDR    EQU     5817H
PRG_03A_ADDR    EQU     5818H
PRG_03B_ADDR    EQU     5819H
PRG_04A_ADDR    EQU     581AH
PRG_04B_ADDR    EQU     581BH
PRG_05A_ADDR    EQU     581CH
PRG_05B_ADDR    EQU     581DH

PRG_06A_ADDR    EQU     581EH
PRG_06B_ADDR    EQU     581FH
PRG_07A_ADDR    EQU     5820H
PRG_07B_ADDR    EQU     5821H
PRG_08A_ADDR    EQU     5822H
PRG_08B_ADDR    EQU     5823H
PRG_09A_ADDR    EQU     5824H
PRG_09B_ADDR    EQU     5825H
PRG_10A_ADDR    EQU     5826H
PRG_10B_ADDR    EQU     5827H
PRG_11A_ADDR    EQU     5828H
PRG_11B_ADDR    EQU     5829H

PRG_12A_ADDR    EQU     582AH
PRG_12B_ADDR    EQU     582BH
PRG_13A_ADDR    EQU     582CH
PRG_13B_ADDR    EQU     582DH
PRG_14A_ADDR    EQU     582EH
PRG_14B_ADDR    EQU     582FH
PRG_15A_ADDR    EQU     5830H
PRG_15B_ADDR    EQU     5831H
PRG_16A_ADDR    EQU     5832H
PRG_16B_ADDR    EQU     5833H
PRG_17A_ADDR    EQU     5834H
PRG_17B_ADDR    EQU     5835H

VALU_BASE_ADDR  EQU     5836H       ;<-6 FOR GENNERLPUS

SOL_W1_ADDR     EQU     5836H
SOL_C1_ADDR     EQU     5838H
SOL_V1_ADDR     EQU     583AH

SOL_W2_ADDR     EQU     583CH
SOL_C2_ADDR     EQU     583EH
SOL_V2_ADDR     EQU     5840H

SOL_W3_ADDR     EQU     5842H
SOL_C3_ADDR     EQU     5844H
SOL_V3_ADDR     EQU     5846H

SOL_W4_ADDR     EQU     5848H
SOL_C4_ADDR     EQU     584AH
SOL_V4_ADDR     EQU     584CH

SOL_W5_ADDR     EQU     584EH
SOL_C5_ADDR     EQU     5850H
SOL_V5_ADDR     EQU     5852H

SOL_W6_ADDR     EQU     5854H
SOL_C6_ADDR     EQU     5856H
SOL_V6_ADDR     EQU     5858H

TUN_WDNLIM_ADDR EQU     585AH
TUN_WUPLIM_ADDR EQU     585CH

TUN_CDNLIM_ADDR EQU     585EH
TUN_CUPLIM_ADDR EQU     5860H

TUN_VDNLIM_ADDR EQU     5862H
TUN_VUPLIM_ADDR EQU     5864H

TUN_W_ADDR      EQU     5866H
TUN_C_ADDR      EQU     5868H
TUN_V_ADDR      EQU     586AH

PARA00_ADDR     EQU     586CH
PARA01_ADDR     EQU     586EH
PARA02_ADDR     EQU     5870H
PARA03_ADDR     EQU     5872H

AD1ZERO_ADDR    EQU     5900H           ;SET WATT CONFIG
AD1GAIN_ADDR    EQU     5902H
AD2ZERO_ADDR    EQU     5904H
AD2GAIN_ADDR    EQU     5906H
AD3ZERO_ADDR    EQU     5908H
AD3GAIN_ADDR    EQU     590AH
AD4ZERO_ADDR    EQU     590CH
AD4GAIN_ADDR    EQU     590EH
AD5ZERO_ADDR    EQU     5910H
AD5GAIN_ADDR    EQU     5912H
AD6ZERO_ADDR    EQU     5914H
AD6GAIN_ADDR    EQU     5916H

SET_EADR        EQU     0100H

RXBUF_ADDR      EQU     5920H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
U16CS2_ADDR     EQU     BEFBH   ;10111110 11111011      PRESS KEY
U16CS5_ADDR     EQU     BFFDH   ;10111111 11111101      CONTROL RELAY
PUSCPU_ADDR     EQU     6FFFH   ;01101111 11111111      8051 COMM TO RX
PUSV_ADDR       EQU     77FFH   ;01110111 11111111      PUS VOLTAGE
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;8051-P1
LED             REG     P1.0
EWP             REG     P1.1
SCL             REG     P1.2
SDA             REG     P1.3
ADS0            REG     P1.4
ADS1            REG     P1.5
ADS2            REG     P1.6
BUZZER          REG     P1.7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;8051-P3
JA0             REG     P3.2    ;PIN12  ;INT0
ADRC            REG     P3.3
JA2             REG     P3.4    ;PIN14  ;T0
JA1             REG     P3.5    ;PIN15  ;T1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADBUF0          EQU     10H
ADBUF1          EQU     11H
ADBUF2          EQU     12H
ADBUF3          EQU     13H
ADBUF4          EQU     14H
ADBUF5          EQU     15H
ADBUF6          EQU     16H
ADBUF7          EQU     17H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;20H
TXOUT_F         REG     20H.0
PUSH_F          REG     20H.1
PULSEON_F       REG     20H.2

;21H
VSWROUT_F       REG     21H.3
RYA             REG     21H.4
RYB             REG     21H.5
RADIOUT_F       REG     21H.6

;22H
S01_W           REG     22H.0
S02_W           REG     22H.1
S03_W           REG     22H.2
S04_W           REG     22H.3
S05_W           REG     22H.4
S06_W           REG     22H.5
SON_W           REG     22H.6
SOFF_W          REG     22H.7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FLAGA           EQU     20H
U19OUT          EQU     21H
KEY             EQU     22H
PULSE_ONOFF     EQU     23H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EEADR0          EQU     30H
EEADR1          EQU     31H
TXTIME0         EQU     32H
TXTIME1         EQU     33H
CHKSUM0         EQU     34H
CHKSUM1         EQU     35H
AD_CNT          EQU     36H
LED_CNT         EQU     37H
PULSE_MOD       EQU     38H
PULSE_CNT       EQU     39H
VOLT_L          EQU     3AH
VOLT_H          EQU     3BH
TX232_MOD       EQU     3CH
TX232_CNT       EQU     3DH
TXCHKSUM0       EQU     3EH
TXCHKSUM1       EQU     3FH

TXR1            EQU     40H
TXR2            EQU     41H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
AD1VALU0        EQU     60H
AD1VALU1        EQU     61H
AD2VALU0        EQU     62H
AD2VALU1        EQU     63H
AD3VALU0        EQU     64H
AD3VALU1        EQU     65H
AD4VALU0        EQU     66H
AD4VALU1        EQU     67H
AD5VALU0        EQU     68H
AD5VALU1        EQU     69H
AD6VALU0        EQU     6AH
AD6VALU1        EQU     6BH
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSH_STACK_K    EQU     70H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        SYMBOLS ON              ;;
        ORG     00H             ;;
        JMP     START           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
START:                                  ;;
        MOV     SP,#PUSH_STACK_K        ;;
        CALL    CLRRAM                  ;;
                                        ;;
        CALL    INIT_RS232              ;;
        CALL    LOADDATA                ;;
                                        ;;
;       CALL    LOADEE_TEST             ;;
        MOV     DPTR,#5800H             ;;
        MOV     A,#0                    ;;
        MOV     FLAGA,A                 ;;
        MOV     U19OUT,A                ;;
        MOV     KEY,A                   ;;
        MOV     PULSE_ONOFF,A           ;;
                                        ;;
        MOV     AD_CNT,A                ;;
        MOV     LED_CNT,A               ;;
        MOV     PULSE_MOD,A             ;;
        MOV     PULSE_CNT,A             ;;
        MOV     TX232_MOD,A             ;;
        MOV     TX232_CNT,A             ;;
                                        ;;
        MOV     U19OUT,#0               ;;
        SETB    RYA                     ;;
        SETB    RYB                     ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
                                        ;;
        CLR     ADRC                    ;;
        SETB    PULSEON_F               ;;
        MOV     A,#0                    ;;
        CALL    SET_PUSV                ;;
        CALL    LETPUSON                ;;
        CALL    BEEP                    ;;
        JMP     MAIN                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:                                   ;;
        INC     LED_CNT                 ;;
        MOV     A,LED_CNT               ;;
        XRL     A,#01000000B            ;;
        JNZ     MAIN1                   ;;
        CPL     LED                     ;;
        MOV     A,#0                    ;;
        MOV     LED_CNT,A               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN1:                                  ;;
        CALL    TX232_PRG               ;;
        CALL    ADFILT                  ;;
        CALL    KEYBO                   ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,PULSE_MOD             ;;
        CJNE    A,#0,MAIN2              ;;
        JNB     S01_W,$+6               ;;
        LJMP    S01_PRG                 ;;
        JNB     S02_W,$+6               ;;
        LJMP    S02_PRG                 ;;
        JNB     S03_W,$+6               ;;
        LJMP    S03_PRG                 ;;
        JNB     S04_W,$+6               ;;
        LJMP    S04_PRG                 ;;
        JNB     S05_W,$+6               ;;
        LJMP    S05_PRG                 ;;
        JNB     S06_W,$+6               ;;
        LJMP    S06_PRG                 ;;
        JNB     SON_W,$+6               ;;
        LJMP    SON_PRG                 ;;
        JNB     SOFF_W,$+6              ;;
        LJMP    SOFF_PRG                ;;
        JMP     MAIN                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN2:                                  ;;
        CJNE    A,#1,MAIN3              ;;
        MOV     DPTR,#TUN_V_ADDR        ;;
        CALL    GET_SOL                 ;;
        MOV     A,VOLT_L                ;;
        CALL    SET_PUSV                ;;
        CALL    COMM                    ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        JB      PULSEON_F,MAIN2_1       ;;
        MOV     A,#0                    ;;
        JMP     MAIN2_2                 ;;
MAIN2_1:                                ;;
        MOV     A,#49H                  ;;
MAIN2_2:                                ;;
        MOVX    @DPTR,A                 ;;
        MOV     PULSE_MOD,#0            ;;
        JMP     MAIN                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN3:                                  ;;
        CALL    GET_SOL                 ;;
        MOV     A,VOLT_L                ;;
        CALL    SET_PUSV                ;;
        CALL    COMM                    ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        JB      PULSEON_F,MAIN3_1       ;;
        MOV     A,#0                    ;;
        JMP     MAIN3_2                 ;;
MAIN3_1:                                ;;
        MOV     A,#49H                  ;;
MAIN3_2:                                ;;
        MOVX    @DPTR,A                 ;;
        MOV     PULSE_MOD,#0            ;;
        JMP     MAIN                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
S01_PRG:                                ;;
        MOV     PULSE_CNT,#0            ;;
        JMP     MAIN_LOOPB              ;;
S02_PRG:                                ;;
        MOV     PULSE_CNT,#1            ;;
        JMP     MAIN_LOOPB              ;;
S03_PRG:                                ;;
        MOV     PULSE_CNT,#2            ;;
        JMP     MAIN_LOOPB              ;;
S04_PRG:                                ;;
        MOV     PULSE_CNT,#3            ;;
        JMP     MAIN_LOOPB              ;;
S05_PRG:                                ;;
        MOV     PULSE_CNT,#4            ;;
        JMP     MAIN_LOOPB              ;;
S06_PRG:                                ;;
        MOV     PULSE_CNT,#5            ;;
        JMP     MAIN_LOOPB              ;;
SON_PRG:                                ;;
        SETB    PULSEON_F               ;;
        JMP     MAIN_LOOPB              ;;
SOFF_PRG:                               ;;
        CLR     PULSEON_F               ;;
        JMP     MAIN_LOOPB              ;;
MAIN_LOOPB:                             ;;
        MOV     A,#0                    ;;
        CALL    SET_PUSV                ;;
        CALL    LETPUSON                ;;
        JMP     MAIN                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LETPUSON:                               ;;
        MOV     DPTR,#SOL_V1_ADDR       ;;
        MOV     A,PULSE_CNT             ;;
        MOV     B,#6                    ;;
        MUL     AB                      ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        CALL    GET_SOL                 ;;
        MOV     A,VOLT_L                ;;
        CALL    SET_PUSV                ;;
        CALL    COMM                    ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        JB      PULSEON_F,LETPUSON1     ;;
        MOV     A,#0                    ;;
        JMP     LETPUSON2               ;;
LETPUSON1:                              ;;
        MOV     A,#49H                  ;;
LETPUSON2:                              ;;
        MOVX    @DPTR,A                 ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_PRG:                              ;;
        JNB     TI,$+4                  ;;
        RET                             ;;
        MOV     A,TX232_MOD             ;;
        CJNE    A,#0,$+6                ;;
        LJMP    TX232A                  ;;
        CJNE    A,#1,$+6                ;;
        LJMP    TX232B                  ;;
        CJNE    A,#2,$+6                ;;
        LJMP    TX232C                  ;;
        CJNE    A,#3,$+6                ;;
        LJMP    TX232D                  ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232A:                                 ;;
        MOV     A,TX232_CNT             ;;
        CJNE    A,#0,TX232A1            ;;
        MOV     TXCHKSUM0,#0            ;;
        MOV     TXCHKSUM1,#0            ;;
        MOV     B,#1                    ;;
        CALL    TX232_OUT               ;;
        JMP     TX232A4                 ;;
TX232A1:                                ;;
        CJNE    A,#25,TX232A2           ;;
        MOV     A,TXCHKSUM0             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232A4                 ;;
TX232A2:                                ;;
        CJNE    A,#26,TX232A3           ;;
        MOV     A,TXCHKSUM1             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232A4                 ;;
TX232A3:                                ;;
        MOV     DPTR,#AD1ZERO_ADDR      ;;
        MOV     A,TX232_CNT             ;;
        DEC     A                       ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        CALL    TX232_SEND              ;;
        CLR     C                       ;;
        CALL    TXADD_CHKSUM            ;;
TX232A4:                                ;;
        INC     TX232_CNT               ;;
        MOV     A,TX232_CNT             ;;
        XRL     A,#27                   ;;
        JNZ     TX232A5                 ;;
        MOV     TX232_CNT,#0            ;;
        INC     TX232_MOD               ;;
TX232A5:                                ;;
        MOV     DPTR,#5800H             ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232B:                                 ;;
        MOV     A,TX232_CNT             ;;
        CJNE    A,#0,TX232B1            ;;
        MOV     TXCHKSUM0,#0            ;;
        MOV     TXCHKSUM1,#0            ;;
        MOV     B,#3                    ;;
        CALL    TX232_OUT               ;;
        JMP     TX232B4                 ;;
TX232B1:                                ;;
        CJNE    A,#13,TX232B2           ;;
        MOV     A,TXCHKSUM0             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232B4                 ;;
TX232B2:                                ;;
        CJNE    A,#14,TX232B3           ;;
        MOV     A,TXCHKSUM1             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232B4                 ;;
TX232B3:                                ;;
        MOV     A,#AD1VALU0             ;;
        MOV     R0,A                    ;;
        MOV     A,TX232_CNT             ;;
        DEC     A                       ;;
        ADD     A,R0                    ;;
        MOV     R0,A                    ;;
        MOV     A,@R0                   ;;
        CALL    TX232_SEND              ;;
        CLR     C                       ;;
        CALL    TXADD_CHKSUM            ;;
TX232B4:                                ;;
        INC     TX232_CNT               ;;
        MOV     A,TX232_CNT             ;;
        XRL     A,#15                   ;;
        JNZ     TX232B5                 ;;
        MOV     TX232_CNT,#0            ;;
        INC     TX232_MOD               ;;
TX232B5:                                ;;
        MOV     DPTR,#5800H             ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232C:                                 ;;
        MOV     A,TX232_CNT             ;;
        CJNE    A,#0,TX232C1            ;;
        MOV     TXCHKSUM0,#0            ;;
        MOV     TXCHKSUM1,#0            ;;
        MOV     B,#5                    ;;
        CALL    TX232_OUT               ;;
        JMP     TX232C4                 ;;
TX232C1:                                ;;
        CJNE    A,#99,TX232C2           ;;
        MOV     A,TXCHKSUM0             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232C4                 ;;
TX232C2:                                ;;
        CJNE    A,#100,TX232C3          ;;
        MOV     A,TXCHKSUM1             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232C4                 ;;
TX232C3:                                ;;
        MOV     DPTR,#PRG_00A_ADDR      ;;
        MOV     A,TX232_CNT             ;;
        DEC     A                       ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        CALL    TX232_SEND              ;;
        CLR     C                       ;;
        CALL    TXADD_CHKSUM            ;;
TX232C4:                                ;;
        INC     TX232_CNT               ;;
        MOV     A,TX232_CNT             ;;
        XRL     A,#101                  ;;
        JNZ     TX232C5                 ;;
        MOV     TX232_CNT,#0            ;;
        INC     TX232_MOD               ;;
TX232C5:                                ;;
        MOV     DPTR,#5800H             ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232D:                                 ;;
        MOV     A,TX232_CNT             ;;
        CJNE    A,#0,TX232D1            ;;
        MOV     TXCHKSUM0,#0            ;;
        MOV     TXCHKSUM1,#0            ;;
        MOV     B,#7                    ;;
        CALL    TX232_OUT               ;;
        JMP     TX232D5                 ;;
TX232D1:                                ;;
        CJNE    A,#3,TX232D2            ;;
        MOV     A,TXCHKSUM0             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232D5                 ;;
TX232D2:                                ;;
        CJNE    A,#4,TX232D3            ;;
        MOV     A,TXCHKSUM1             ;;
        CALL    TX232_SEND              ;;
        JMP     TX232D5                 ;;
TX232D3:                                ;;
        CJNE    A,#1,TX232D4            ;;
        MOV     A,PULSE_CNT             ;;
        CALL    TX232_SEND              ;;
        CLR     C                       ;;
        CALL    TXADD_CHKSUM            ;;
        JMP     TX232D5                 ;;
TX232D4:                                ;;
        CJNE    A,#2,TX232D5            ;;
        MOV     A,PULSE_MOD             ;;
        CALL    TX232_SEND              ;;
        CLR     C                       ;;
        CALL    TXADD_CHKSUM            ;;
TX232D5:                                ;;
        INC     TX232_CNT               ;;
        MOV     A,TX232_CNT             ;;
        XRL     A,#5                    ;;
        JNZ     TX232D6                 ;;
        MOV     TX232_CNT,#0            ;;
        MOV     TX232_MOD,#0            ;;
TX232D6:                                ;;
        MOV     DPTR,#5800H             ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_OUT:                      ;;
        CLR     TI              ;;
        MOV     A,B             ;;
        MOV     C,P             ;;
        CPL     C               ;;
        MOV     TB8,C           ;;
        MOV     SBUF,A          ;;
        CLR     C               ;;
        CALL    TXDATA          ;;
        JC      $+3             ;;
        RET                     ;;
        NOP                     ;;
        NOP                     ;;
        CALL    RX232_PRG       ;;
        NOP                     ;;
        NOP                     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_SEND:                     ;;
        MOV     B,A             ;;
        ANL     A,#0FH          ;;
        XRL     A,#30H          ;;
        MOV     TXR1,A          ;;
        MOV     A,B             ;;
        SWAP    A               ;;
        ANL     A,#0FH          ;;
        XRL     A,#30H          ;;
        MOV     TXR2,A          ;;
        MOV     A,TXR1          ;;
        MOV     B,A             ;;
        CALL    TX232_OUT       ;;
        MOV     A,TXR2          ;;
        MOV     B,A             ;;
        CALL    TX232_OUT       ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
KEYBO:                                  ;;
        MOV     KEY,#0                  ;;
        MOV     DPTR,#U16CS2_ADDR       ;;
        MOVX    A,@DPTR                 ;;
        XRL     A,#255                  ;;
        MOV     R4,A                    ;;
        MOV     A,R4                    ;;
        JNZ     KEYBO1                  ;;
        JMP     KEYBO_END               ;;
KEYBO1:                                 ;;
        MOV     A,R4                    ;;
        MOV     KEY,A                   ;;
        RET                             ;;
KEYBO_END:                              ;;
        CALL    RX232_PRG               ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOADEE_TEST:                            ;;
        MOV     DPTR,#SOL_W1_ADDR       ;;
        MOV     R0,#24H                 ;;
LOADEE_TEST1:                           ;;
        MOVX    A,@DPTR                 ;;
        MOV     @R0,A                   ;;
        INC     DPTR                    ;;
        INC     R0                      ;;
        MOV     A,R0                    ;;
        XRL     A,#2FH                  ;;
        JZ      LOADEE_TEST2            ;;
        JMP     LOADEE_TEST1            ;;
LOADEE_TEST2:                           ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
GET_SOL:                                ;;
        MOVX    A,@DPTR                 ;;
        MOV     VOLT_L,A                ;;
        INC     DPTR                    ;;
        MOVX    A,@DPTR                 ;;
        MOV     VOLT_H,A                ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
SET_PUSV:                               ;;
        PUSH    0                       ;;
        PUSH    1                       ;;
        PUSH    2                       ;;
        PUSH    3                       ;;
        MOV     R1,#0                   ;;
        JZ      SET_PUSV0               ;;
        PUSH    A                       ;;
        MOV     DPTR,#PARA01_ADDR       ;;
        MOVX    A,@DPTR                 ;;
        POP     B                       ;;
        MUL     AB                      ;;
        MOV     R1,A                    ;;
        MOV     R2,B                    ;;
        MOV     R3,#128                 ;;
        CALL    D2D_1D                  ;;
        MOV     A,R1                    ;;
        PUSH    A                       ;;
        MOV     DPTR,#PARA00_ADDR       ;;
        MOVX    A,@DPTR                 ;;
        MOV     R0,A                    ;;
        POP     A                       ;;
        ADD     A,R0                    ;;
        MOV     R1,A                    ;;
SET_PUSV0:                              ;;
        MOV     R3,#8                   ;;
SET_PUSV1:                              ;;
        MOV     A,R1                    ;;
        RRC     A                       ;;
        MOV     R1,A                    ;;
        MOV     A,R2                    ;;
        RLC     A                       ;;
        MOV     R2,A                    ;;
        DJNZ    R3,SET_PUSV1            ;;
        MOV     A,R2                    ;;
        MOV     DPTR,#PUSV_ADDR         ;;
        MOVX    @DPTR,A                 ;;
        CLR     JA2                     ;;
        SETB    JA2                     ;;
        CLR     JA2                     ;;
        SETB    JA2                     ;;
        CLR     JA2                     ;;
        SETB    JA2                     ;;
        CALL    RX232_PRG               ;;
        POP     3                       ;;
        POP     2                       ;;
        POP     1                       ;;
        POP     0                       ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
COMMSEG:                                ;;
        CALL    RBT64                   ;;
        PUSH    A                       ;;
        CALL    RBT64                   ;;
        MOV     R2,A                    ;;
        POP     A                       ;;
        MOV     R1,A                    ;;
        MOV     R3,#100                 ;;
        CALL    D2D_1D                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,R4                    ;;
        JNZ     COMMSEG1                ;;
        MOV     R4,#100                 ;;
        DEC     R1                      ;;
COMMSEG1:                               ;;
        MOV     A,R4                    ;;
        CALL    OUTDATA                 ;;
        CALL    DLYMS                   ;;
        MOV     A,R1                    ;;
        CALL    OUTDATA                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RBT64                   ;;
        MOV     R4,A                    ;;
        CALL    RBT64                   ;;
        MOV     R5,A                    ;;
        MOV     A,R4                    ;;
        CLR     C                       ;;
        SUBB    A,#25                   ;;
        MOV     R4,A                    ;;
        MOV     A,R5                    ;;
        SUBB    A,#0                    ;;
        MOV     R5,A                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,R4                    ;;
        MOV     R1,A                    ;;
        MOV     A,R5                    ;;
        MOV     R2,A                    ;;
        MOV     R3,#100                 ;;
        CALL    D2D_1D                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,R1                    ;;
        MOV     R5,A                    ;;
        MOV     A,R2                    ;;
        MOV     R6,A                    ;;
        MOV     A,R4                    ;;
        JNZ     COMMSEG2                ;;
        MOV     R4,#100                 ;;
        MOV     A,R1                    ;;
        CLR     C                       ;;
        SUBB    A,#1                    ;;
        MOV     R5,A                    ;;
        MOV     A,R2                    ;;
        SUBB    A,#0                    ;;
        MOV     R6,A                    ;;
COMMSEG2:                               ;;
        MOV     A,R4                    ;;
        CALL    OUTDATA                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    DLYMS                   ;;
        MOV     A,R5                    ;;
        CALL    OUTDATA                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RBT64                   ;;
        MOV     A,R6                    ;;
        CALL    OUTDATA                 ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
COMM:                                   ;;
        PUSH    0                       ;;
        PUSH    1                       ;;
        PUSH    2                       ;;
        PUSH    3                       ;;
        PUSH    4                       ;;
        PUSH    5                       ;;
        PUSH    6                       ;;
        PUSH    7                       ;;
COMM_PRG:                               ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        MOV     A,#0                    ;;
        MOVX    @DPTR,A                 ;;
        CALL    DLYMS                   ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR     JA1                     ;;
        MOV     CHKSUM0,#0              ;;
        MOV     CHKSUM1,#0              ;;
COMM0:                                  ;;
        CALL    DLYMS                   ;;
        JB      JA2,COMM0               ;;
        CALL    DLYMS                   ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     B,PULSE_CNT             ;;
        MOV     A,PULSE_MOD             ;;
        CJNE    A,#1,$+6                ;;
        MOV     B,#6                    ;;
        CJNE    A,#2,$+6                ;;
        MOV     B,#7                    ;;
        MOV     A,B                     ;;
        CALL    OUTDATA                 ;;
        CALL    DLYMS                   ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     EEADR0,#<SET_EADR+60    ;;
        MOV     EEADR1,#>SET_EADR+60    ;;
        MOV     R7,#6                   ;;
COMM1:                                  ;;
        CALL    COMMSEG                 ;;
        CALL    RBT64                   ;;
        DJNZ    R7,COMM1                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    OUTDATA                 ;;NO USE
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     EEADR0,#<SET_EADR+108   ;;
        MOV     EEADR1,#>SET_EADR+108   ;;
        CALL    COMMSEG                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    DLYMS                   ;;NO USE
        CALL    RBT64                   ;;
        CALL    OUTDATA                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     EEADR0,#<SET_EADR+24    ;;
        MOV     EEADR1,#>SET_EADR+24    ;;
        MOV     R7,#36                  ;;
COMM2:                                  ;;
        CALL    RBT64                   ;;
        CALL    OUTDATA                 ;;
        DJNZ    R7,COMM2                ;;
        CALL    DLYMS                   ;;
        MOV     A,CHKSUM0               ;;
        CALL    OUTDATA1                ;;
        CALL    DLYMS                   ;;
        MOV     A,CHKSUM1               ;;
        CALL    OUTDATA1                ;;
        MOV     R4,#0                   ;;
COMM3:                                  ;;
        CALL    DLYMS                   ;;
        JB      JA2,COMM4               ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        MOV     A,#0                    ;;
        MOVX    @DPTR,A                 ;;
        SETB    JA1                     ;;
        CALL    DLY01S                  ;;
        JMP     COMM_PRG                ;;
COMM4:                                  ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        MOV     A,#0                    ;;
        MOVX    @DPTR,A                 ;;
        CALL    DLYMS                   ;;
        SETB    JA1                     ;;
        CALL    DLYMS                   ;;
        POP     7                       ;;
        POP     6                       ;;
        POP     5                       ;;
        POP     4                       ;;
        POP     3                       ;;
        POP     2                       ;;
        POP     1                       ;;
        POP     0                       ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
OUTDATA:                                ;;
        PUSH    A                       ;;
        ADD     A,CHKSUM0               ;;
        MOV     CHKSUM0,A               ;;
        MOV     A,#0                    ;;
        ADDC    A,CHKSUM1               ;;
        MOV     CHKSUM1,A               ;;
        POP     A                       ;;
OUTDATA1:                               ;;
        MOV     DPTR,#PUSCPU_ADDR       ;;
        MOVX    @DPTR,A                 ;;
        NOP                             ;;
        NOP                             ;;
        CLR     JA0                     ;;
        CALL    DLYMS                   ;;
        SETB    JA0                     ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_ERR:                              ;;
        CLR     C                       ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG:                              ;;
        JB      RI,$+4                  ;;
        RET                             ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     CHKSUM0,#0              ;;
        MOV     CHKSUM1,#0              ;;
        MOV     TX232_CNT,#0            ;;
        MOV     A,SBUF                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CJNE    A,#1,RX232_20           ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     R7,#0                   ;;
RX232_10:                               ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        CLR     C                       ;;
        MOV     A,SBUF                  ;;
        MOVX    @DPTR,A                 ;;
        CLR     C                       ;;
        CALL    ADD_CHKSUM              ;;
        INC     DPTR                    ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#26                   ;;
        JNZ     RX232_10                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R2,A                    ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R3,A                    ;;
        MOV     A,R2                    ;;
        XRL     A,CHKSUM0               ;;
        JNZ     RX232_ERR               ;;
        MOV     A,R3                    ;;
        XRL     A,CHKSUM1               ;;
        JNZ     RX232_ERR               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     R7,#0                   ;;
RX232_11:                               ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     B,A                     ;;
        MOV     DPTR,#AD1ZERO_ADDR      ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOV     A,B                     ;;
        MOVX    @DPTR,A                 ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#24                   ;;
        JNZ     RX232_11                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RADIVSWROUT             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     EEADR0,#<SET_EADR       ;;
        MOV     EEADR1,#>SET_EADR       ;;
        MOV     DPTR,#AD1ZERO_ADDR      ;;
        MOV     R7,#24                  ;;
        CALL    SAVE_SET                ;;
        MOV     EEADR0,#<SET_EADR       ;;
        MOV     EEADR1,#>SET_EADR       ;;
        MOV     DPTR,#AD1ZERO_ADDR      ;;
        MOV     R7,#24                  ;;
        CALL    LOAD_SET                ;;
        MOV     TX232_MOD,#3
        MOV     TX232_CNT,#0
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_20:                               ;;
        CJNE    A,#2,RX232_30           ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     R7,#0                   ;;
RX232_21:                               ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        CLR     C                       ;;
        MOV     A,SBUF                  ;;
        MOVX    @DPTR,A                 ;;
        CLR     C                       ;;
        CALL    ADD_CHKSUM              ;;
        INC     DPTR                    ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#36                   ;;
        JNZ     RX232_21                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R2,A                    ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R3,A                    ;;
        MOV     A,R2                    ;;
        XRL     A,CHKSUM0               ;;
        JNZ     RX232_ERR1              ;;
        MOV     A,R3                    ;;
        XRL     A,CHKSUM1               ;;
        JNZ     RX232_ERR1              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     R7,#0                   ;;
RX232_22:                               ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     B,A                     ;;
        MOV     DPTR,#PRG_00A_ADDR      ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOV     A,B                     ;;
        MOVX    @DPTR,A                 ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#36                   ;;
        JNZ     RX232_22                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     EEADR0,#<SET_EADR+24    ;;
        MOV     EEADR1,#>SET_EADR+24    ;;
        MOV     DPTR,#PRG_00A_ADDR      ;;
        MOV     R7,#36                  ;;
        CALL    SAVE_SET                ;;
        MOV     EEADR0,#<SET_EADR+24    ;;
        MOV     EEADR1,#>SET_EADR+24    ;;
        MOV     DPTR,#PRG_00A_ADDR      ;;
        MOV     R7,#36                  ;;
        CALL    LOAD_SET                ;;
        MOV     TX232_MOD,#1
        MOV     TX232_CNT,#0
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_ERR1:                             ;;
        CLR     C                       ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_30:                               ;;
        CJNE    A,#3,RX232_ERR1         ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     R7,#0                   ;;
RX232_31:                               ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        CLR     C                       ;;
        MOV     A,SBUF                  ;;
        MOVX    @DPTR,A                 ;;
        CLR     C                       ;;
        CALL    ADD_CHKSUM              ;;
        INC     DPTR                    ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#66                   ;;
        JNZ     RX232_31                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R2,A                    ;;
        CALL    RXDATA                  ;;
        JC      $+3                     ;;
        RET                             ;;
        MOV     A,SBUF                  ;;
        MOV     R3,A                    ;;
        MOV     A,R2                    ;;
        XRL     A,CHKSUM0               ;;
        JNZ     RX232_ERR1              ;;
        MOV     A,R3                    ;;
        XRL     A,CHKSUM1               ;;
        JNZ     RX232_ERR1              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     R7,#0                   ;;
RX232_32:                               ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     B,A                     ;;
        MOV     DPTR,#VALU_BASE_ADDR    ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOV     A,B                     ;;
        MOVX    @DPTR,A                 ;;
        INC     R7                      ;;
        MOV     A,R7                    ;;
        XRL     A,#62                   ;;
        JNZ     RX232_32                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     DPTR,#RXBUF_ADDR        ;;READ PULSE_CNT
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     PULSE_CNT,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC     R7                      ;;READ PULSE_MOD
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     PULSE_MOD,A             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC     R7                      ;;READ PULSE_ONOFF
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        MOV     PULSE_ONOFF,A           ;;
        JNZ     RX232_33                ;;
        CLR     PULSEON_F               ;;
        JMP     RX232_34                ;;
RX232_33:                               ;;
        SETB    PULSEON_F               ;;
RX232_34:                               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        INC     R7                      ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        CJNE    A,#11,RX232_35          ;;RYA RYB MODE
        CLR     RYA                     ;;
        SETB    RYB                     ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        JMP     RX232_38                ;;
RX232_35:                               ;;
        CJNE    A,#22,RX232_36          ;;
        SETB    RYA                     ;;
        CLR     RYB                     ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        JMP     RX232_38                ;;
RX232_36:                               ;;
        CJNE    A,#33,RX232_37          ;;
        CLR     RYA                     ;;
        CLR     RYB                     ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        JMP     RX232_38                ;;
RX232_37:                               ;;
        SETB    RYA                     ;;
        SETB    RYB                     ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_38:                               ;;
        MOV     EEADR0,#<SET_EADR+60    ;;
        MOV     EEADR1,#>SET_EADR+60    ;;
        MOV     DPTR,#VALU_BASE_ADDR    ;;
        MOV     R7,#62                  ;;
        CALL    SAVE_SET                ;;
        MOV     EEADR0,#<SET_EADR+60    ;;
        MOV     EEADR1,#>SET_EADR+60    ;;
        MOV     DPTR,#VALU_BASE_ADDR    ;;
        MOV     R7,#62                  ;;
        CALL    LOAD_SET                ;;
        CALL    LETPUSON                ;;
        MOV     TX232_MOD,#1
        MOV     TX232_CNT,#0
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOAD_SET:                       ;;
        CALL    RBT64           ;;
        MOVX    @DPTR,A         ;;
        INC     DPTR            ;;
        DJNZ    R7,LOAD_SET     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
SAVE_SET:                       ;;
        CALL    RBT64           ;;
        MOV     R0,A            ;;
        MOVX    A,@DPTR         ;;
        MOV     B,A             ;;
        INC     DPTR            ;;
        XRL     A,R0            ;;
        JNZ     SAVE_SET2       ;;
        DJNZ    R7,SAVE_SET     ;;
        RET                     ;;
SAVE_SET2:                      ;;
        MOV     A,EEADR0        ;;
        CLR     C               ;;
        SUBB    A,#1            ;;
        MOV     EEADR0,A        ;;
        MOV     A,EEADR1        ;;
        SUBB    A,#0            ;;
        MOV     EEADR1,A        ;;
        MOV     A,B             ;;
        CALL    WBT64           ;;
        DJNZ    R7,SAVE_SET     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADDDPTR:                        ;;
       ADD      A,DPL           ;;
       MOV      DPL,A           ;;
       MOV      A,#0            ;;
       ADDC     A,DPH           ;;
       MOV      DPH,A           ;;
       RET                      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

RELAYHAHA:
        CPL     RYB
        MOV     DPTR,#U16CS5_ADDR
        MOV     A,U19OUT
        MOVX    @DPTR,A
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RADIVSWROUT:                            ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;RADI_OUT
        CJNE    A,#12,RADI1             ;;
        SETB    RADIOUT_F               ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        JMP     RADI2                   ;;
RADI1:                                  ;;
        CLR     RADIOUT_F               ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
RADI2:                                  ;;
        INC     R7                      ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
VSWROUT:                                ;;
        MOV     DPTR,#RXBUF_ADDR        ;;
        MOV     A,R7                    ;;
        CLR     C                       ;;
        CALL    ADDDPTR                 ;;
        MOVX    A,@DPTR                 ;;
        CJNE    A,#33,VSWROUT1          ;;
        SETB    VSWROUT_F               ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
        JMP     VSWROUT2                ;;
VSWROUT1:                               ;;
        CLR     VSWROUT_F               ;;
        MOV     DPTR,#U16CS5_ADDR       ;;
        MOV     A,U19OUT                ;;
        MOVX    @DPTR,A                 ;;
VSWROUT2:                               ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXDATA:                         ;;
        MOV     TXTIME0,#0      ;;
        MOV     TXTIME1,#0      ;;
TXDATA0:                        ;;
        JB      TI,TXDATA1      ;;
        MOV     A,#1            ;;
        ADD     A,TXTIME0       ;;
        MOV     TXTIME0,A       ;;
        MOV     A,#0            ;;
        ADDC    A,TXTIME1       ;;
        MOV     TXTIME1,A       ;;
        CLR     C               ;;
        MOV     A,TXTIME1       ;;
        SUBB    A,#100          ;;
        JC      TXDATA0         ;;
        CLR     C               ;;
        RET                     ;;
TXDATA1:                        ;;
        CLR     TI              ;;
        SETB    C               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXDATA:                         ;;
        MOV     TXTIME0,#0      ;;
        MOV     TXTIME1,#0      ;;
RXDATA0:                        ;;
        JB      RI,RXDATA1      ;;
        MOV     A,#1            ;;
        ADD     A,TXTIME0       ;;
        MOV     TXTIME0,A       ;;
        MOV     A,#0            ;;
        ADDC    A,TXTIME1       ;;
        MOV     TXTIME1,A       ;;
        CLR     C               ;;
        MOV     A,TXTIME1       ;;
        SUBB    A,#100          ;;
        JC      RXDATA0         ;;
        CLR     C               ;;
        RET                     ;;
RXDATA1:                        ;;
        CLR     RI              ;;
        SETB    C               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LOADDATA:                               ;;
        MOV     EEADR0,#<SET_EADR       ;;
        MOV     EEADR1,#>SET_EADR       ;;
        MOV     DPTR,#AD1ZERO_ADDR      ;;
        MOV     R7,#24                  ;;
        CALL    LOAD_SET                ;;
        MOV     EEADR0,#<SET_EADR+24    ;;
        MOV     EEADR1,#>SET_EADR+24    ;;
        MOV     DPTR,#PRG_00A_ADDR      ;;
        MOV     R7,#36                  ;;
        CALL    LOAD_SET                ;;
        MOV     EEADR0,#<SET_EADR+60    ;;
        MOV     EEADR1,#>SET_EADR+60    ;;
        MOV     DPTR,#VALU_BASE_ADDR    ;;
        MOV     R7,#62                  ;;
        CALL    LOAD_SET                ;;
        RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXADD_CHKSUM:                   ;;
        MOV     A,TXR1          ;;
        ADD     A,TXCHKSUM0     ;;
        MOV     TXCHKSUM0,A     ;;
        JNC     TXADD_CHKSUM1   ;;
        INC     TXCHKSUM1       ;;
TXADD_CHKSUM1:                  ;;
        CLR     C               ;;
        MOV     A,TXR2          ;;
        ADD     A,TXCHKSUM0     ;;
        MOV     TXCHKSUM0,A     ;;
        JNC     TXADD_CHKSUM2   ;;
        INC     TXCHKSUM1       ;;
TXADD_CHKSUM2:                  ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADD_CHKSUM:                     ;;
        ADD     A,CHKSUM0       ;;
        MOV     CHKSUM0,A       ;;
        JNC     ADD_CHKSUM1     ;;
        INC     CHKSUM1         ;;
ADD_CHKSUM1:                    ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INPUTADA:                       ;;
        MOV     DPTR,#DFFEH     ;;
        CLR     ADRC            ;;
        MOVX    @DPTR,A         ;;
        PUSH    7               ;;
        MOV     R7,#20          ;;
        DJNZ    R7,$            ;;
        POP     7               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        SETB    ADRC            ;;
        MOVX    A,@DPTR         ;;
        SWAP    A               ;;
        PUSH    A               ;;
        ANL     A,#0FH          ;;
        MOV     R3,A            ;;
        POP     A               ;;
        ANL     A,#11110000B    ;;
        MOV     R2,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     DPTR,#DFFFH     ;;
        MOVX    A,@DPTR         ;;
        SWAP    A               ;;
        ANL     A,#00001111B    ;;
        ORL     A,R2            ;;
        MOV     R2,A            ;;
        CLR     ADRC            ;;
        NOP                     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADFILT:                         ;;
        MOV     A,AD_CNT        ;;
        SWAP    A               ;;
        MOV     R0,A            ;;
        MOV     A,P1            ;;
        ANL     A,#8FH          ;;
        ORL     A,R0            ;;
        MOV     P1,A            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    INPUTADA        ;;
        CALL    INPUTADA        ;;
        MOV     ADBUF0,R2       ;;
        MOV     ADBUF1,R3       ;;
        CALL    INPUTADA        ;;
        MOV     ADBUF2,R2       ;;
        MOV     ADBUF3,R3       ;;
        CALL    INPUTADA        ;;
        MOV     ADBUF4,R2       ;;
        MOV     ADBUF5,R3       ;;
        CALL    INPUTADA        ;;
        MOV     ADBUF6,R2       ;;
        MOV     ADBUF7,R3       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADFILT00:                       ;;
        CLR     C               ;;
        MOV     A,ADBUF2        ;;
        SUBB    A,ADBUF0        ;;
        MOV     A,ADBUF3        ;;
        SUBB    A,ADBUF1        ;;
        JNC     ADFILT1         ;;
        MOV     A,ADBUF0        ;;
        XCH     A,ADBUF2        ;;
        XCH     A,ADBUF0        ;;
        MOV     A,ADBUF1        ;;
        XCH     A,ADBUF3        ;;
        XCH     A,ADBUF1        ;;
ADFILT1:                        ;;
        CLR     C               ;;
        MOV     A,ADBUF4        ;;
        SUBB    A,ADBUF2        ;;
        MOV     A,ADBUF5        ;;
        SUBB    A,ADBUF3        ;;
        JNC     ADFILT2         ;;
        MOV     A,ADBUF2        ;;
        XCH     A,ADBUF4        ;;
        XCH     A,ADBUF2        ;;
        MOV     A,ADBUF3        ;;
        XCH     A,ADBUF5        ;;
        XCH     A,ADBUF3        ;;
ADFILT2:                        ;;
        CLR     C               ;;
        MOV     A,ADBUF6        ;;
        SUBB    A,ADBUF4        ;;
        MOV     A,ADBUF7        ;;
        SUBB    A,ADBUF5        ;;
        JNC     ADFILT3         ;;
        MOV     A,ADBUF4        ;;
        XCH     A,ADBUF6        ;;
        XCH     A,ADBUF4        ;;
        MOV     A,ADBUF5        ;;
        XCH     A,ADBUF7        ;;
        XCH     A,ADBUF5        ;;
ADFILT3:                        ;;
        CLR     C               ;;
        MOV     A,ADBUF4        ;;
        SUBB    A,ADBUF2        ;;
        MOV     A,ADBUF5        ;;
        SUBB    A,ADBUF3        ;;
        JNC     ADFILT4         ;;
        MOV     A,ADBUF2        ;;
        XCH     A,ADBUF4        ;;
        XCH     A,ADBUF2        ;;
        MOV     A,ADBUF3        ;;
        XCH     A,ADBUF5        ;;
        XCH     A,ADBUF3        ;;
ADFILT4:                        ;;
        CLR     C               ;;
        MOV     A,ADBUF2        ;;
        SUBB    A,ADBUF0        ;;
        MOV     A,ADBUF3        ;;
        SUBB    A,ADBUF1        ;;
        JNC     ADFILT5         ;;
        MOV     A,ADBUF0        ;;
        XCH     A,ADBUF2        ;;
        XCH     A,ADBUF0        ;;
        MOV     A,ADBUF1        ;;
        XCH     A,ADBUF3        ;;
        XCH     A,ADBUF1        ;;
ADFILT5:                        ;;
        MOV     A,ADBUF2        ;;
        ADD     A,ADBUF4        ;;
        MOV     R2,A            ;;
        MOV     A,ADBUF3        ;;
        ADDC    A,ADBUF5        ;;
        MOV     R3,A            ;;
        CLR     C               ;;
        MOV     A,R3            ;;
        RRC     A               ;;
        MOV     R3,A            ;;
        MOV     A,R2            ;;
        RRC     A               ;;
        MOV     R2,A            ;;
        MOV     A,AD_CNT        ;;
        CLR     C               ;;
        RLC     A               ;;
        ADD     A,#AD1VALU0     ;;
        MOV     R0,A            ;;
        MOV     A,R2            ;;
        MOV     @R0,A           ;;
        INC     R0              ;;
        MOV     A,R3            ;;
        MOV     @R0,A           ;;
        INC     AD_CNT          ;;
        MOV     A,AD_CNT        ;;
        CLR     C               ;;
        XRL     A,#6            ;;
        JNZ     ADFILT6         ;;
        MOV     AD_CNT,#0       ;;
ADFILT6:                        ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;DELAY PRG
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DELAY:                          ;;
        MOV     R6,#50          ;;
$1:                             ;;
        MOV     R7,#200         ;;
$2:                             ;;
        DJNZ    R7,$2           ;;
        DJNZ    R6,$1           ;;
        DJNZ    R5,DELAY        ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLYMS:                          ;;
        MOV     A,#1            ;;
DLYMX:                          ;;
        PUSH    6               ;;
        PUSH    7               ;;
        MOV     R6,A            ;;
DLY1:                           ;;
        MOV     R7,#250         ;;
DLY2:                           ;;
        NOP                     ;;
        NOP                     ;;
        DJNZ    R7,DLY2         ;;
        DJNZ    R6,DLY1         ;;
        POP     7               ;;
        POP     6               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;USE R7,R6,R5
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLY01S:                         ;;
        MOV     R7,#1           ;;
        JMP     DLY01X_0        ;;
DLY01X:                         ;;
        JZ      DLY01X_RET      ;;
        MOV     R7,A            ;;
DLY01X_0:                       ;;
        MOV     R6,#200         ;;
DLY01X_1:                       ;;
        MOV     R5,#250         ;;
DLY01X_2                        ;;
        NOP                     ;;<M24
        NOP                     ;;<M24
        DJNZ    R5,DLY01X_2     ;;
        DJNZ    R6,DLY01X_1     ;;
        DJNZ    R7,DLY01X_0     ;;
DLY01X_RET:                     ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;EEPROM USE 24C64
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTART:                         ;;
        SETB    SDA             ;;
        CLR     SCL             ;;
        SETB    SCL             ;;
        NOP                     ;;
        NOP                     ;;
        CLR     SDA             ;;
        CLR     SCL             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTOP:                          ;;
        CLR     SDA             ;;
        SETB    SCL             ;;
        NOP                     ;;
        NOP                     ;;
        SETB    SDA             ;;
        CLR     SCL             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT1:                        ;;
        SETB    SDA             ;;
        SETB    SCL             ;;
        CLR     SCL             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT0:                        ;;
        CLR     SDA             ;;
        SETB    SCL             ;;
        CLR     SCL             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EETX:                           ;;
        PUSH    1               ;;
        MOV     A,#8            ;;
        MOV     R1,A            ;;
EETXLP:                         ;;
        CLR     SDA             ;;
        MOV     A,R2            ;;
        JNB     ACC.7,$+5       ;;
        SETB    SDA             ;;
        SETB    SCL             ;;
        CLR     SCL             ;;
        MOV     A,R2            ;;
        RLC     A               ;;
        MOV     R2,A            ;;
        DJNZ    R1,EETXLP       ;;
        POP     1               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERX:                           ;;
        PUSH    1               ;;
        MOV     A,#8            ;;
        MOV     R1,A            ;;
        MOV     R0,#0           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERXLP:                         ;;
        SETB    SDA             ;;
        SETB    SCL             ;;
        MOV     A,R0            ;;
        RL      A               ;;
        JNB     SDA,$+5         ;;
        SETB    ACC.0           ;;
        MOV     R0,A            ;;
        CLR     SCL             ;;
        DJNZ    R1,EERXLP       ;;
        POP     1               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RBT64:                          ;;
        PUSH    0               ;;
        PUSH    1               ;;
        PUSH    2               ;;
        CALL    BSTART          ;;
        MOV     A,#10100000B    ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,EEADR1        ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,EEADR0        ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
RBT640:                         ;;
        CALL    BSTART          ;;
        MOV     A,#10100001B    ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL    EERX            ;;
RBT64_E:                        ;;
        CALL    BITOUT1         ;;
        CALL    BSTOP           ;;
        INC     EEADR0          ;;
        MOV     A,EEADR0        ;;
        JNZ     $+4             ;;
        INC     EEADR1          ;;
        MOV     A,R0            ;;
        POP     2               ;;
        POP     1               ;;
        POP     0               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WBT64:                          ;;
        PUSH    0               ;;
        PUSH    1               ;;
        PUSH    2               ;;
        CLR     EWP             ;;
        MOV     R0,A            ;;
        CALL    BSTART          ;;
        MOV     A,#10100000B    ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        MOV     A,EEADR1        ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,EEADR0        ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV     A,R0            ;;
        MOV     R2,A            ;;
        CALL    EETX            ;;
        CALL    BITOUT0         ;;
        CALL    BSTOP           ;;
        MOV     A,#8            ;;
        CALL    DLYMX           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        SETB    EWP             ;;
        INC     EEADR0          ;;
        MOV     A,EEADR0        ;;
        JNZ     $+4             ;;
        INC     EEADR1          ;;
        POP     2               ;;
        POP     1               ;;
        POP     0               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BEEP:                           ;;
        PUSH    0               ;;
        PUSH    1               ;;
        MOV     R1,#250         ;;
BEEP1:                          ;;
        MOV     R0,#120         ;;
        DJNZ    R0,$            ;;
        CPL     BUZZER          ;;
        DJNZ    R1,BEEP1        ;;
        POP     1               ;;
        POP     0               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; R2R1/R3=R2R1                  ;;
; R2R1%R3=R5R4                  ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
D2D_1D:                         ;;
        PUSH    6               ;;
        MOV     R4,#0           ;;
        MOV     R5,#0           ;;
        MOV     R6,#16          ;;
D2D_1D1:                        ;;
        CLR     C               ;;
        MOV     A,R1            ;;
        RLC     A               ;;
        MOV     R1,A            ;;
        MOV     A,R2            ;;
        RLC     A               ;;
        MOV     R2,A            ;;
        MOV     A,R4            ;;
        RLC     A               ;;
        MOV     R4,A            ;;
        MOV     A,R5            ;;
        RLC     A               ;;
        MOV     R5,A            ;;
        CLR     C               ;;
        MOV     A,R4            ;;
        SUBB    A,R3            ;;
        MOV     A,R5            ;;
        SUBB    A,#0            ;;
        JC      D2D_1D2         ;;
        MOV     A,R4            ;;
        SUBB    A,R3            ;;
        MOV     R4,A            ;;
        MOV     R5,#0           ;;
        MOV     A,#1            ;;
        ORL     A,R1            ;;
        MOV     R1,A            ;;
D2D_1D2:                        ;;
        DJNZ    R6,D2D_1D1      ;;
        POP     6               ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CLRRAM:                         ;;
        MOV     R0,#0           ;;
CLRRAM1:                        ;;
        MOV     A,#0            ;;
        MOV     @R0,A           ;;
        INC     R0              ;;
        MOV     A,R0            ;;
        SUBB    A,#6EH          ;;
        JC      CLRRAM1         ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_RS232:                     ;;
        CLR     TR1             ;;
        MOV     SCON,#D0H       ;;
        MOV     TMOD,#20H       ;;
        MOV     TH1,#0FDH       ;;
        CLR     TI              ;;
        CLR     RI              ;;
        SETB    TR1             ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        END

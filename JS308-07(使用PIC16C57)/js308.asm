      LIST P=16C57,R=DEC
;;  DEVICE PIC16C57,HS_OSC,WDT_ON,PROTECT_ON,20MhZ


PUSW_ADR        EQU 10H
DUTY_ADR        EQU 12H

DIRT            EQU   0
TCC             EQU   1
PC              EQU   2
PSW             EQU   3
FSR             EQU   4

PORTA           EQU   5
PORTB           EQU   6
PORTC           EQU   7

;PORTA
PULS            EQU 0  ;0
PULSV           EQU 1  ;1  ;NORMAL HIGH ,LOW ERROR
ERROUT          EQU 2  ;1
EX_RST          EQU 3  ;0

;PORTB
IN_RST          EQU 0
ERRW_LED        EQU 1  ;1
ERRV_LED        EQU 2  ;10
ERRD_LED        EQU 3  ;10
;INRST           EQU 3  ;0
;ED6            EQU 4  ;0
SDA             EQU 5  ;10
SCL             EQU 6  ;0
SWP             EQU 7  ;1

;PORTC
LED             EQU 0  ;1
;YB             EQU 1  ;10
;ED4            EQU 2  ;10
;UZ             EQU 3  ;0
;ED6            EQU 4  ;0
;WP             EQU 5  ;10
;CL             EQU 6  ;0
GATE             EQU 7  ;1









C               EQU 0
Z               EQU 2
PP              EQU 2

;FLAGA

PULS_F          EQU 0
;YB_F           EQU 1
;0_F            EQU 2
;1_F            EQU 3
;2_F            EQU 4
;YAH_F          EQU 5
;3_F            EQU 6
;EST_F          EQU 7


;E_F            EQU 0
;IR_F           EQU 1
;DR64_F         EQU 2
;HG_F           EQU 3
;CODE_F         EQU 4
;REVC_F0        EQU 5
;REVC_F1        EQU 6
;TOP_F          EQU 7

FLAGA           EQU 08H
ADDR            EQU 09H
;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;
R0              EQU 0AH
R1              EQU 0BH
R2              EQU 0CH
R3              EQU 0DH
R4              EQU 0EH
R5              EQU 0FH



H_CNT            EQU 10H
L_CNT            EQU 11H
DUTY_CNT         EQU 12H
H_LIM            EQU 13H
DUTY_LIM         EQU 14H
;HKDUTY_CNT      EQU 15H
;BASET_CNT       EQU 16H

;ED_CNT0         EQU 17H
;ED_CNT1         EQU 18H
;UTYK            EQU 19H
;WLIM            EQU 1AH
;WSET            EQU 1BH
;ADDR            EQU 1CH
;EMP2           EQU 1DH
;EMP3           EQU 1EH
;EMP1           EQU 1FH

       ORG 0
       GOTO INIT



;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLYMS;                        ;;
       MOVLW 1                ;;
DLYMX;                        ;;
       MOVWF R1               ;;
       MOVLW 1                ;;
       MOVWF R0               ;;
       GOTO DLY01S1           ;;
DLY01S;                       ;;
       MOVLW 1                ;;
DLY01X;                       ;;
       MOVWF R0               ;;
DLY01S0;                      ;;
       MOVLW 200              ;;
       MOVWF R1               ;;
DLY01S1;                      ;;
       MOVLW 250              ;;
       MOVWF R2               ;;
DLY01S2;                      ;;
       CLRWDT                 ;;
       DECFSZ   R2            ;;
       GOTO DLY01S2           ;;
       DECFSZ   R1            ;;
       GOTO DLY01S1           ;;
       DECFSZ   R0            ;;
       GOTO DLY01S0           ;;
       RETLW 0                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;7
BSTART:
       BSF PORTB,SDA
       NOP
       BCF PORTB,SCL
       NOP
       NOP
       NOP
       NOP
       BSF PORTB,SCL
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SDA
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SCL
       RETLW 0
;6
BSTOP;
       BCF PORTB,SDA
       NOP
       NOP
       BSF PORTB,SCL
       NOP
       NOP
       NOP
       NOP
       NOP
       BSF PORTB,SDA
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SCL
       RETLW 0

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;7                             ;;
BITOUT1;                       ;;
       MOVLW 10000000B         ;;
       TRIS PORTB              ;;
       BSF PORTB,SDA           ;;
       NOP
       NOP
       NOP
       NOP
       BSF PORTB,SCL           ;;
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SCL           ;;
       RETLW 0                 ;;
;7                             ;;
BITOUT0;                       ;;
       MOVLW 10000000B         ;;
       TRIS PORTB              ;;
       BCF PORTB,SDA           ;;
       NOP
       NOP
       NOP
       NOP
       BSF PORTB,SCL           ;;
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SCL           ;;
       RETLW 0                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;75                            ;;
EETX;                          ;;
       MOVLW 8                 ;;
       MOVWF R1                ;;
EETXLP;                        ;;
       BSF PORTB,SDA           ;;
       BTFSS R2,7              ;;
       BCF PORTB,SDA           ;;
       NOP
       NOP
       BSF PORTB,SCL           ;;
       NOP
       NOP
       NOP
       NOP
       BCF PORTB,SCL           ;;
       RLF R2                  ;;
       DECFSZ   R1             ;;
       GOTO EETXLP             ;;
       RETLW 0                 ;;
                               ;;
EERX;                          ;;
       MOVLW 10100000B         ;;
       TRIS PORTB              ;;
       MOVLW 8                 ;;
       MOVWF R1                ;;
EERXLP;                        ;;
       RLF R0                  ;;
       BSF PORTB,SCL           ;;
       NOP
       NOP
       NOP
       NOP
       BCF R0,0                ;;
       BTFSC PORTB,SDA         ;;
       BSF R0,0                ;;
       BCF PORTB,SCL           ;;
       DECFSZ   R1             ;;
       GOTO EERXLP             ;;
       RETLW 0                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WBYTE;                         ;;
       MOVWF R0                ;;
       CALL BSTART             ;;
       MOVLW 10100000B         ;;
       MOVWF R2                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       MOVF ADDR,W             ;;
       MOVWF R2                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       MOVF R0,W               ;;
       MOVWF R2                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       CALL BSTOP              ;;
       MOVLW 100               ;;
       CALL DLYMX              ;;
       INCF ADDR               ;;
       RETLW 0                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RBYTE;                         ;;
       CALL BSTART             ;;9
       MOVLW 10100000B         ;;1
       MOVWF R2                ;;1
       CALL EETX               ;;77
       CALL BITOUT0            ;;9
;                              ;;
       MOVF ADDR,W             ;;1
       MOVWF R2                ;;1
       CALL EETX               ;;77
       CALL BITOUT0            ;;9
RBYTE0;                        ;;
       CALL BSTART             ;;9
       MOVLW 10100001B         ;;1
       MOVWF R2                ;;1
       CALL EETX               ;;77
       CALL BITOUT0            ;;9
       CALL EERX               ;;
RBYTE_E;                       ;;
       CALL BITOUT1            ;;
       CALL BSTOP              ;;
       INCF ADDR               ;;
       RETLW 0                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

WAIT_WEE:
       MOVLW 11100001B
       TRIS PORTB
       MOVLW 100
       CALL DLYMX
       BTFSS PORTB,SWP
       GOTO WAIT_WEE
       BTFSS PORTB,SWP
       GOTO WAIT_WEE



;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT:                           ;;
       CLRWDT                   ;;
       MOVLW 00001011B          ;;
       MOVWF PORTA              ;;
       MOVLW 00001011B          ;;
       TRIS PORTA               ;;
       MOVLW 00000001B          ;;
       MOVWF PORTB              ;;
       MOVLW 10000001B          ;;
       TRIS PORTB               ;;
       MOVLW 00000000B          ;;
       MOVWF PORTC              ;;
       TRIS PORTC               ;;
       CLRF FSR                 ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 00001111B          ;;
       OPTION                   ;;
       CALL DLY01S              ;;
       BTFSS PORTB,SWP          ;;
       GOTO WAIT_WEE            ;;
INIT_RAM;                       ;;
       BCF PORTC,GATE           ;;
       CLRF PORTB               ;;
       BSF PORTC,LED            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW PUSW_ADR           ;;
       MOVWF ADDR               ;;
       CALL RBYTE               ;;
       MOVF R0,W                ;;
       MOVWF H_LIM              ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW DUTY_ADR           ;;
       MOVWF ADDR               ;;
       CALL RBYTE               ;;
       MOVF R0,W                ;;
       MOVWF DUTY_LIM           ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 44                 ;;
       SUBWF DUTY_LIM,W         ;;
       BTFSC PSW,C              ;;
       GOTO INIT_EE             ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 120                ;;
       SUBWF H_LIM,W            ;;
       BTFSS PSW,C              ;;
       GOTO MAIN0               ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_EE:
       MOVLW 22
       MOVWF DUTY_LIM
       MOVLW 108
       MOVWF H_LIM

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN0:                          ;;
        CLRF H_CNT              ;;
        CLRF L_CNT              ;;
        CLRF DUTY_CNT           ;;
        BSF PORTC,GATE          ;;
MAIN01:                         ;;
        CLRWDT                  ;;
        BTFSS PORTA,PULS        ;;
        GOTO MAIN01             ;;
MAIN:                           ;;
        BTFSS PORTA,PULS        ;;
        GOTO PULS_L             ;;
PULS_H:                         ;;
        BSF PORTC,GATE          ;;
        CLRWDT                  ;;
        NOP                     ;;
        NOP                     ;;
        INCF H_CNT              ;;
        MOVF H_LIM,W            ;;
        SUBWF H_CNT,W           ;;
        BTFSS PSW,C             ;;
        GOTO MAIN               ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
PULS_L:                         ;;
        BCF PORTC,GATE          ;;
PULS_L1:                        ;;
        INCF L_CNT              ;;
        MOVF H_CNT,W            ;;
        SUBWF L_CNT,W           ;;
        BTFSS PSW,C             ;;
        GOTO PULS_L2            ;;
        CLRF L_CNT              ;;
        INCF DUTY_CNT           ;;
        MOVF DUTY_LIM,W         ;;
        SUBWF DUTY_CNT,W        ;;
        BTFSS PSW,C             ;;
        GOTO PULS_L1            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
PULS_L1A:                       ;;
        CLRWDT                  ;;
        BTFSC PORTA,PULS        ;;
        GOTO PULS_L1A           ;;
        GOTO MAIN0              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PULS_L2:                        ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        GOTO PULS_L1            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





        ORG 7FFH
        GOTO INIT




       END

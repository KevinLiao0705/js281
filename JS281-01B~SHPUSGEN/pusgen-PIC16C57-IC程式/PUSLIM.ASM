      LIST P=16C57,R=DEC
;;  DEVICE PIC16C57,HS_OSC,WDT_ON,PROTECT_ON,20MhZ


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
;WP             EQU 5  ;10
;CL             EQU 6  ;0
;DA             EQU 7  ;1

;PORTC
;YA             EQU 0  ;1
;YB             EQU 1  ;10
;ED4            EQU 2  ;10
;UZ             EQU 3  ;0
;ED6            EQU 4  ;0
;WP             EQU 5  ;10
ERRLED          EQU 6  ;0
GATE             EQU 7  ;1









C               EQU 0
Z               EQU 2
PP              EQU 2

;FLAGA

DUTY_F          EQU 0
;RRLED_F        EQU 1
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

;UF_CNT          EQU 17H
;UF_CNT0         EQU 18H
;UF_CNT1         EQU 19H
;RRLED_CNT0      EQU 1AH
;RRLED_CNT1      EQU 1BH
;BUF1            EQU 1CH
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


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT;                           ;;
       CLRWDT                   ;;
       MOVLW 00001011B          ;;
       MOVWF PORTA              ;;
       MOVLW 00001011B          ;;
       TRIS PORTA               ;;
       MOVLW 00000001B          ;;
       MOVWF PORTB              ;;
       MOVLW 00000001B          ;;
       TRIS PORTB               ;;
       MOVLW 00000000B          ;;
       MOVWF PORTC              ;;
       TRIS PORTC               ;;
       BSF PORTC,GATE           ;; 
       CLRF FSR                 ;;
       CLRF FLAGA               ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 00001111B          ;;
       OPTION                   ;;
       CALL DLY01S              ;;
INIT_RAM;                       ;;
       BSF PORTC,GATE           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:                           ;;
        NOP                     ;;
        MOVLW 94
        MOVWF H_LIM
        MOVLW 15
        MOVWF DUTY_LIM
WAIT_LOW:                       ;;
        CLRWDT                  ;;
        BTFSC PORTA,PULS        ;;
        GOTO WAIT_LOW           ;;
        BTFSC PORTA,PULS        ;;
        GOTO WAIT_LOW           ;;
        BCF PORTC,GATE          ;;
WAIT_HIGH:                      ;;
        CLRWDT                  ;;
        BTFSS PORTA,PULS        ;;
        GOTO WAIT_HIGH          ;;
RECHK:                          ;;
        CLRF DUTY_CNT           ;;
        CLRF L_CNT              ;;
        MOVLW 1                 ;;
        MOVWF H_CNT             ;;
        BCF FLAGA,DUTY_F        ;;        
PULS_HIGH:                      ;;
        BTFSS PORTA,PULS        ;;
        GOTO PULS_LOW           ;;
        CLRWDT                  ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        INCF H_CNT              ;;
        MOVF H_LIM,W            ;;300US
        SUBWF H_CNT,W           ;;
        BTFSS PSW,C             ;;
        GOTO PULS_HIGH          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY_ERR:                       ;;
        NOP                     ;;
WOVER:                          ;;
        BSF PORTC,GATE          ;;
        MOVLW 100               ;;
        MOVWF R1                ;;
WOVER0:                         ;;
        MOVLW 99                ;;
        CALL DLYUX              ;;
        DECFSZ R1               ;;
        GOTO WOVER0             ;;
        GOTO MAIN               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PULS_LOW:                       ;;
        BTFSC PORTA,PULS        ;;
        GOTO CHK_DUTY           ;;
        CLRWDT                  ;;
        INCF L_CNT              ;;
        MOVF H_CNT,W            ;;
        SUBWF L_CNT,W           ;;
        BTFSS PSW,C             ;;
        GOTO PULS_LOW1          ;;
        CLRF L_CNT              ;;
        INCF DUTY_CNT           ;;
        MOVF DUTY_LIM,W         ;;
        SUBWF DUTY_CNT,W        ;;
        BTFSC PSW,C             ;;
        BSF FLAGA,DUTY_F        ;;         
        GOTO PULS_LOW           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
PULS_LOW1:                      ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        GOTO PULS_LOW           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;        
CHK_DUTY:
        BTFSC FLAGA,DUTY_F
        GOTO RECHK                
        GOTO DUTY_ERR
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;X+1 (uS)
DLYUX:
        MOVWF R0
DLYUX1:
        CLRWDT
        NOP
        DECFSZ R0
        GOTO DLYUX1
        NOP
        RETLW 0


























        ORG 7FFH
        GOTO INIT




       END

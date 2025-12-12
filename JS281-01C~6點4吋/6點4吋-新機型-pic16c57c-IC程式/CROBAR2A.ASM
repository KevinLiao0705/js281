      LIST P=16C57,R=DEC
;;  DEVICE PIC16C57,XT_OSC,WDT_OFF,PROTECT_ON


DIRT            EQU   0
TCC             EQU   1
PC              EQU   2
PSW             EQU   3
FSR             EQU   4

PORTA           EQU   5
PORTB           EQU   6
PORTC           EQU   7

;PORTA
S1              EQU 0  ;0
S2              EQU 1  ;1
S3              EQU 2  ;1
LED1            EQU 3  ;0

;PORTB
LED2            EQU 0  ;1
LED3            EQU 1  ;10
LED4            EQU 2  ;10
LED5            EQU 3  ;0
LED6            EQU 4  ;0
EWP             EQU 5  ;10
SCL             EQU 6  ;0
SDA             EQU 7  ;1

;PORTC
RYA             EQU 0  ;1
RYB             EQU 1  ;10
;ED4            EQU 2  ;10
BUZ             EQU 3  ;0
;ED6            EQU 4  ;0
;WP             EQU 5  ;10
;CL             EQU 6  ;0
TRST            EQU 7  ;1









C               EQU 0
Z               EQU 2
PP              EQU 2

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT;                           ;;
       CLRWDT                   ;;
       MOVLW 00000111B          ;;
       MOVWF PORTA              ;;
       TRIS PORTA               ;;
       MOVLW 11111111B          ;;
       MOVWF PORTB              ;;
       TRIS PORTB               ;;
       MOVLW 00000000B          ;;
       MOVWF PORTC              ;;
       TRIS PORTC               ;;
       CLRF FSR                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 00001111B          ;;
       OPTION                   ;;
       CLRF PORTC               ;;
MAIN                            ;;
       CLRWDT                   ;;
       MOVF PORTB,W             ;;
       XORLW 10000000B          ;;
       IORWF PORTC              ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       BTFSC PORTA,1            ;;
       CLRF PORTC               ;;
       BTFSC PORTA,1            ;;
       BCF PORTA,3              ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 00011011B          ;;
       ANDWF PORTC,W            ;;
       BTFSS PSW,Z              ;;
       BSF PORTA,3              ;;
       BTFSC PORTA,2            ;;
       BSF PORTA,3              ;;
       GOTO MAIN                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


       ORG 1FFH
       GOTO INIT
       END

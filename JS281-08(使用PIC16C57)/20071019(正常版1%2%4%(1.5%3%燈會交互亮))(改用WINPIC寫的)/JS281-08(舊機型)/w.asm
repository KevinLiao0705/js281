      LIST P=16C57,R=DEC
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;  DEVICE PIC16C57,HS_OSC,WDT_ON,PROTECT_ON,20MhZ
;;JS281-08 USE PIC16C57
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DIRT            EQU   0
TCC             EQU   1
PC              EQU   2
PSW             EQU   3
FSR             EQU   4

PORTA           EQU   5
PORTB           EQU   6
PORTC           EQU   7

;PORTA
LED_1           EQU 0  ;0
LED_2           EQU 1  ;1  ;NORMAL HIGH ,LOW ERROR
LED_4           EQU 2  ;1
PUS             EQU 3  ;0

;PORTB
SW_1            EQU 0
SW_2            EQU 1  ;1
SW_4            EQU 2  ;10

C               EQU 0
Z               EQU 2
PP              EQU 2

;FLAGA
PUSH_F          EQU 0
KEYBO_F         EQU 1
DUTY0_F         EQU 2
DUTY1_F         EQU 3

FLAGA           EQU 08H
MODE            EQU 09H
NOSW_CNT        EQU 0AH
R0              EQU 0BH
R1              EQU 0CH
SWTIME          EQU 0DH
MODE_CNT        EQU 0EH
LED_CNT         EQU 0FH
R2              EQU 10H
R3              EQU 11H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
       ORG 0
       GOTO INIT
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_LED:                         ;決定哪個LED的燈亮
       ADDWF PC
       RETLW 00000110B  ;0     1
       RETLW 00000101B  ;1     2
       RETLW 00000011B  ;2     4
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;(W+1)US IN(20MHZ)
DLYUX:
       MOVWF R0
DLYUX1:
       CLRWDT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               NOP
       DECFSZ R0
       GOTO DLYUX1
       NOP
       RETLW 0
;;(100X+1)uS
DLY100X:
       MOVWF R1
DLY100X0:
       MOVLW 99
       MOVWF R0
DLY100X1:
       CLRWDT
       NOP
       DECFSZ R0
       GOTO DLY100X1
       NOP
       DECFSZ R1
       GOTO DLY100X0
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;20 STEP
CHKSW:
       BTFSC FLAGA,KEYBO_F      ;如果KEYBO_F=1  跳到CHKSW0
       GOTO CHKSW0
       MOVLW 3
       SUBWF MODE,0
       BTFSC PSW,C
       GOTO CHKSW0
       MOVF MODE,W              ;           =0  取MODE值到W
       CALL MODE_LED            ;依照MODE抓值到PORTA點燈
       MOVWF PORTA
       RETLW 0
CHKSW0:
       BCF FLAGA,KEYBO_F        ;把KEYBO_F清為0
       MOVF PORTB,W             ;抓按鍵值來檢查
       XORLW 0FFH
       ANDLW 07H
       MOVWF R0                 ;抓完的值丟到R0
       BTFSC PSW,Z              ;檢查Z旗標0就跳到YESSW
       GOTO NOSW                ;         1就跳到NOSW
       SUBWF R3,0
       BTFSC PSW,Z
       GOTO MAIN
       INCF R2
       MOVLW 30
       SUBWF R2,0
       BTFSC PSW,C
       GOTO YESSW
       GOTO MAIN
YESSW:
       CLRF R2
       CLRF LED_CNT
       CLRF NOSW_CNT            ;把沒按鍵計數器清為0(NOSW_CNT)
       BTFSC FLAGA,PUSH_F       ;如果PUSH_F=0就把他設為1
       RETLW 0                  ;          =1就跳出(已經有按鍵正在處理)
       BSF FLAGA,PUSH_F
       MOVF R0,W
       MOVWF R3
       MOVF MODE,W
       MOVWF R1                 ;R1存入之前的MODE
       MOVF R0,W
       BTFSC R0,0               ;檢查剛剛抓到的按鍵來決定MODE1~4
       MOVLW 0
       BTFSC R0,1
       MOVLW 1
       BTFSC R0,2
       MOVLW 2
       MOVWF MODE               ;存新的MODE到MODE
       RETLW 0
NOSW:
       INCF NOSW_CNT            ;主程式跑25次以後
       MOVLW 10                 ;如果都沒有按鍵被按下
       SUBWF NOSW_CNT,0         ;會自動把PUSH_F清為0
       BTFSC PSW,C              ;(也是防彈跳)
       BCF FLAGA,PUSH_F
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_TBL:                        ;根據抓到的MODE來跳轉什麼MODE
       ADDWF PC
       GOTO MODE0
       GOTO MODE1
       GOTO MODE2
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT:                           ;;
       CLRWDT                   ;;清除看門狗
       MOVLW 00000111B          ;;
       MOVWF PORTA              ;;設PORTA的值
       MOVLW 00000000B          ;;
       TRIS PORTA               ;;設PORTA的IN  OUT
       MOVLW 00000111B          ;;
       MOVWF PORTB              ;;
       MOVLW 00000111B          ;;
       TRIS PORTB               ;;
       MOVLW 00000000B          ;;
       MOVWF PORTC              ;;
       TRIS PORTC               ;;
       CLRF FSR                 ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOVLW 00001111B          ;;
       OPTION                   ;;設定OPTION暫存器  1:128  使用WDT
       MOVLW 250                ;;DELAY參數
       CALL DLY100X             ;;
INIT_RAM:                       ;;
       CLRF FLAGA               ;;
       CLRF MODE
       CLRF MODE_CNT
       CLRF LED_CNT
       CLRF R2
       CLRF R3
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:
       CALL CHKSW       ;;20STEP
       MOVF MODE,W
       GOTO MODE_TBL            ;根據抓到的MODE來跳轉什麼MODE
MODE0:                          ;一般都執行MODE0
       CALL DUTY0
       GOTO MAIN
MODE1:
       CALL DUTY1
       GOTO MAIN
MODE2:
       CALL DUTY2
       GOTO MAIN
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY0:    ;H 8uS L 796uS A 800uS
       BSF PORTA,PUS
       MOVLW 8
       CALL DLYUX
       NOP
       BCF PORTA,PUS
       MOVLW 7
       CALL DLY100X
       MOVLW 108
       CALL DLYUX
       MOVLW 16
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;UP 32+30;14.4US
DUTY1:        ;;H 68uS L 3332uS A 3400uS
       BSF PORTA,PUS
       MOVLW 83
       CALL DLYUX
       NOP
       BCF PORTA,PUS
       MOVLW 33
       CALL DLY100X  ;401
       MOVLW 31
       CALL DLYUX
       MOVLW 68
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY2:        ;;H 256 US L 6144 US  A 6400 US
       BSF PORTA,PUS
       MOVLW 2
       CALL DLY100X
       MOVLW 66
       CALL DLYUX
       NOP
       NOP
       NOP
       NOP
       BCF PORTA,PUS
       MOVLW 61
       CALL DLY100X
       MOVLW 46
       CALL DLYUX
       MOVLW 128
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
       ORG 7FFH
       NOP
       NOP
       GOTO INIT

       END

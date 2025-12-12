      LIST P=16C57,R=DEC
;;  DEVICE PIC16C57,HS_OSC,WDT_ON,PROTECT_ON,20MhZ
;;JS281-08 USE PIC16C57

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
MODE_LED                         ;決定哪個LED的燈亮
       ADDWF PC
       RETLW 00000110B  ;0     1
       RETLW 00000101B  ;1     2
       RETLW 00000011B  ;2     4
       RETLW 00000100B  ;3     3
       RETLW 00000001B  ;4     6
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;(W+1)US IN(20MHZ)
DLYUX
       MOVWF R0
DLYUX1
       CLRWDT
       NOP
       DECFSZ R0
       GOTO DLYUX1
       NOP
       RETLW 0
;;(100X+1)uS
DLY100X
       MOVWF R1
DLY100X0
       MOVLW 99
       MOVWF R0
DLY100X1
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
CHKSW
       BTFSC FLAGA,KEYBO_F      ;如果KEYBO_F=1  跳到CHKSW0
       GOTO CHKSW0
       MOVLW 3
       SUBWF MODE,0
       BTFSC PSW,C
       GOTO CHKSW_1
       MOVF MODE,W              ;           =0  取MODE值到W
       CALL MODE_LED            ;依照MODE抓值到PORTA點燈
       MOVWF PORTA
       RETLW 0
CHKSW_1
       MOVLW 4
       SUBWF MODE,0
       BTFSC PSW,C
       GOTO CHKSW_2
       BTFSC FLAGA,DUTY0_F
       GOTO CHKSW_11
       INCF LED_CNT
       MOVLW 255
       SUBWF LED_CNT,0
       BTFSC PSW,C
       BSF FLAGA,DUTY0_F
       MOVLW 0
       CALL MODE_LED
       MOVWF PORTA
       INCF LED_CNT
       RETLW 0
CHKSW_11
       BTFSS FLAGA,DUTY0_F
       GOTO CHKSW_1
       MOVLW 255
       SUBWF LED_CNT,0
       BTFSC PSW,C
       BCF FLAGA,DUTY0_F
       BCF FLAGA,DUTY1_F
       MOVLW 1
       CALL MODE_LED
       MOVWF PORTA
       INCF LED_CNT
       RETLW 0
CHKSW_2
       BTFSC FLAGA,DUTY1_F
       GOTO CHKSW_21
       INCF LED_CNT
       MOVLW 255
       SUBWF LED_CNT,0
       BTFSC PSW,C
       BSF FLAGA,DUTY1_F
       MOVLW 1
       CALL MODE_LED
       MOVWF PORTA
       INCF LED_CNT
       RETLW 0
CHKSW_21
       BTFSS FLAGA,DUTY1_F
       GOTO CHKSW_2
       MOVLW 255
       SUBWF LED_CNT,0
       BTFSC PSW,C
       BCF FLAGA,DUTY1_F
       BCF FLAGA,DUTY0_F
       MOVLW 2
       CALL MODE_LED
       MOVWF PORTA
       INCF LED_CNT
       RETLW 0
CHKSW0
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
YESSW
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
       MOVLW 3
       SUBWF R0,0       ;IF NEW = 3
       BTFSC PSW,Z
       GOTO YESSW_1
       MOVLW 6
       SUBWF R0,0
       BTFSC PSW,Z
       GOTO YESSW_2
       MOVF R0,W
       BTFSC R0,0               ;檢查剛剛抓到的按鍵來決定MODE1~4
       MOVLW 0
       BTFSC R0,1
       MOVLW 1
       BTFSC R0,2
       MOVLW 2
       GOTO YESSW_3
YESSW_1
       MOVLW 3
       GOTO YESSW_3
YESSW_2
       MOVLW 4
YESSW_3
       MOVWF MODE               ;存新的MODE到MODE
       RETLW 0
NOSW
       INCF NOSW_CNT            ;主程式跑25次以後
       MOVLW 10                 ;如果都沒有按鍵被按下
       SUBWF NOSW_CNT,0         ;會自動把PUSH_F清為0
       BTFSC PSW,C              ;(也是防彈跳)
       BCF FLAGA,PUSH_F
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_TBL                        ;根據抓到的MODE來跳轉什麼MODE
       ADDWF PC
       GOTO MODE0
       GOTO MODE1
       GOTO MODE2
       GOTO MODE3
       GOTO MODE4
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT                            ;;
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
INIT_RAM                        ;;
       CLRF FLAGA               ;;
       CLRF MODE
       CLRF MODE_CNT
       CLRF LED_CNT
       CLRF R2
       CLRF R3
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN
       CALL CHKSW       ;;20STEP
       MOVF MODE,W
       GOTO MODE_TBL            ;根據抓到的MODE來跳轉什麼MODE
MODE0                           ;一般都執行MODE0
       CALL DUTY0
       GOTO MAIN
MODE1
       CALL DUTY1
       GOTO MAIN
MODE2
       CALL DUTY2
       GOTO MAIN
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY0    ;H 1.8uS L 178.2uS A 180uS
       BSF PORTA,PUS
       NOP
       NOP
       NOP
       NOP
       NOP
       NOP
       NOP
       NOP
       BCF PORTA,PUS
       MOVLW 170
       CALL DLYUX
       MOVLW 50
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;UP 32+30;14.4US
DUTY1        ;;H 4uS L 196uS A 200uS
       BSF PORTA,PUS
       NOP
       NOP
       NOP
       MOVLW 2
       CALL DLYUX

       BCF PORTA,PUS
       MOVLW 1
       CALL DLY100X  ;401
       MOVLW 85
       CALL DLYUX
       MOVLW 50
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY2        ;;H 32 US L 768 US  A 800 US
       BSF PORTA,PUS
       NOP
       NOP
       MOVLW 30
       CALL DLYUX
       BCF PORTA,PUS
       MOVLW 6
       CALL DLY100X
       MOVLW 160
       CALL DLYUX
       NOP
       NOP
       NOP
       NOP
       MOVLW 50
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       RETLW 0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE3
       MOVLW 32
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_1
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE3_1
       MOVLW 33
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_2
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE3_2
       MOVLW 34
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_3
       CALL DUTY2
       INCF MODE_CNT
       GOTO MAIN
MODE3_3
       MOVLW 75
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_4
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE3_4
       MOVLW 77
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_5
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE3_5
       MOVLW 78
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_6
       CALL DUTY2
       INCF MODE_CNT
       GOTO MAIN
MODE3_6
       MOVLW 95
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_7
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE3_7
       MOVLW 96
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE3_8
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE3_8
       MOVLW 97
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       NOP
       CALL DUTY2
       INCF MODE_CNT
       MOVLW 98
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       CLRF MODE_CNT
       GOTO MAIN
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE4
       MOVLW 5
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_1
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE4_1
       MOVLW 6
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_2
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE4_2
       MOVLW 11
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_3
       CALL DUTY2
       INCF MODE_CNT
       GOTO MAIN
MODE4_3
       MOVLW 18
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_4
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE4_4
       MOVLW 26
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_5
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE4_5
       MOVLW 30
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_6
       CALL DUTY2
       INCF MODE_CNT
       GOTO MAIN
MODE4_6
       MOVLW 33
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_7
       CALL DUTY0
       INCF MODE_CNT
       GOTO MAIN
MODE4_7
       MOVLW 36
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       GOTO MODE4_8
       CALL DUTY1
       INCF MODE_CNT
       GOTO MAIN
MODE4_8
       MOVLW 37
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       NOP
       CALL DUTY2
       INCF MODE_CNT
       MOVLW 38
       SUBWF MODE_CNT,0
       BTFSC PSW,C
       CLRF MODE_CNT
       GOTO MAIN
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
       ORG 7FFH
       NOP
       NOP
       GOTO INIT

       END

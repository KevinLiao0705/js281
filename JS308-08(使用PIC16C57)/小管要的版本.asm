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
LED_1           EQU 0  ;0
LED_2           EQU 1  ;1  ;NORMAL HIGH ,LOW ERROR
LED_4           EQU 2  ;1
LED_RAMD        EQU 3  ;0

;PORTB
SW_1            EQU 0
SW_2            EQU 1  ;1
SW_4            EQU 2  ;10
SW_RAMD         EQU 3  ;10
INP_CHK         EQU 4  ;0
PUS             EQU 5  ;0
REMOT           EQU 6  ;10
LOC             EQU 7  ;0

;PORTC
DT0             EQU 0  ;1
DT1             EQU 1  ;10
DT2             EQU 2  ;10
DT3             EQU 3  ;0
DT4             EQU 4  ;0
DT5             EQU 5  ;10
DT6             EQU 6  ;0
CHSEL           EQU 7  ;1









C               EQU 0
Z               EQU 2
PP              EQU 2

;FLAGA

PUSH_F          EQU 0
KEYBO_F         EQU 1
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
RAND_CNT        EQU 09H
;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;
DUTY            EQU 0AH
COUNT           EQU 0BH
MODE            EQU 0CH
NOSW_CNT        EQU 0DH
R0              EQU 0EH
R1              EQU 0FH



SWTIME           EQU 10H
;ULSH_CNT1       EQU 11H
;ULSL_CNT0       EQU 12H
;ULSL_CNT1       EQU 13H
;UTY_CNT         EQU 14H
;HKDUTY_CNT      EQU 15H
;BASET_CNT       EQU 16H

;UF_CNT          EQU 17H
;UF_CNT0         EQU 18H
;UF_CNT1         EQU 19H
;FLOW_CNT1       EQU 1AH
;BUF             EQU 1BH
;BUF1            EQU 1CH
;EMP2           EQU 1DH
;EMP3           EQU 1EH
;EMP1           EQU 1FH

       ORG 0
       GOTO INIT

DUTY_TBL
       ADDWF PC
       GOTO DUTY0
       GOTO DUTY1
       GOTO DUTY2
       GOTO DUTY3
       GOTO DUTY4
       GOTO DUTY5
MODE_TBL                        ;根據抓到的MODE來跳轉什麼MODE
       ADDWF PC
       GOTO MODE0
       GOTO MODE1
       GOTO MODE2
       GOTO MODE3
       GOTO MODE4
       GOTO MODE5

MODE_LED                         ;決定哪個LED的燈亮
       ADDWF PC
       RETLW 0
       RETLW 1
       RETLW 2
       RETLW 4
       RETLW 3
       RETLW 6

CODE_TBL
       ADDWF PC
       RETLW 0
       RETLW 1
       RETLW 2
       RETLW 3
       RETLW 4
       RETLW 5

RAND_TBL                        ;根據RAND_CNT來傳回數值
       ADDWF PC
       RETLW 25H ;0
       RETLW 34H ;1
       RETLW 45H ;2
       RETLW 16H ;3
       RETLW 45H ;4
       RETLW 26H ;5
       RETLW 37H ;6
       RETLW 16H ;7
       RETLW 25H ;8
       RETLW 45H ;9
       RETLW 24H ;10
       RETLW 16H ;11
       RETLW 47H ;12
       RETLW 34H ;13
       RETLW 15H ;14
       RETLW 06H ;15
       RETLW 06H ;16
       RETLW 16H ;17
       RETLW 26H ;18
       RETLW 36H ;19
       RETLW 46H ;20
       RETLW 56H ;21
       RETLW 66H ;
       RETLW 76H ;
       RETLW 86H ;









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

;;20 STEP
CHKSW
       BTFSC FLAGA,KEYBO_F      ;如果KEYBO_F=1  跳到CHKSW0
       GOTO CHKSW0
       MOVF MODE,W              ;           =0  取MODE值到W
       CALL MODE_LED            ;依照MODE抓值到PORTA點燈
       MOVWF PORTA
       RETLW 0
CHKSW0
       BCF FLAGA,KEYBO_F        ;把KEYBO_F清為0
       MOVF PORTB,W             ;抓按鍵值來檢查
       XORLW 0FFH
       ANDLW 0FH
       MOVWF R0                 ;抓完的值丟到R0
       BTFSC PSW,Z              ;檢查Z旗標0就跳到YESSW
       GOTO NOSW                ;         1就跳到NOSW
YESSW
       NOP
       NOP
       NOP
       NOP
       CLRF NOSW_CNT            ;把沒按鍵計數器清為0(NOSW_CNT)
       BTFSC FLAGA,PUSH_F       ;如果PUSH_F=0就把他設為1
       RETLW 0                  ;          =1就跳出(已經有按鍵正在處理)
       BSF FLAGA,PUSH_F
       MOVF MODE,W
       MOVWF R1                 ;R1存入之前的MODE
       MOVLW 3
       SUBWF R0,0
       BTFSC PSW,Z
       GOTO YESSW_1
       MOVLW 6
       SUBWF R0,0
       BTFSC PSW,Z
       GOTO YESSW_2
       BTFSC R0,0               ;檢查剛剛抓到的按鍵來決定MODE1~4
       MOVLW 1
       BTFSC R0,1
       MOVLW 2
       BTFSC R0,2
       MOVLW 3
       GOTO YESSW_3
YESSW_1
       MOVLW 4
       GOTO YESSW_3
YESSW_2
       MOVLW 5
YESSW_3
       MOVWF MODE               ;存新的MODE到MODE
       XORWF R1,W               ;跟之前的MODE作檢查(是不是一樣)
       BTFSC PSW,Z
       CLRF MODE                ;MODE一樣就清除剛剛抓的MODE
       CLRF RAND_CNT            ;MODE不一樣就清除RAND_CNT跟COUNT
       CLRF COUNT
       RETLW 0
NOSW
       INCF NOSW_CNT            ;主程式跑25次以後
       MOVLW 10                 ;如果都沒有按鍵被按下
       SUBWF NOSW_CNT,0         ;會自動把PUSH_F清為0
       BTFSC PSW,C              ;(也是防彈跳)
       BCF FLAGA,PUSH_F
       RETLW 0

CODEOUT
       MOVF DUTY,W
       CALL CODE_TBL
       NOP
       MOVWF PORTC
       MOVLW 8
       CALL DLYUX
       NOP
       NOP
       RETLW 0

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT                            ;;
       CLRWDT                   ;;清除看門狗
       MOVLW 00000000B          ;;
       MOVWF PORTA              ;;設PORTA的值
       MOVLW 00000000B          ;;
       TRIS PORTA               ;;設PORTA的IN  OUT
       MOVLW 00011111B          ;;
       MOVWF PORTB              ;;
       MOVLW 00011111B          ;;
       TRIS PORTB               ;;
       MOVLW 10000000B          ;;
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
       CLRF COUNT
       CLRF MODE
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

MAIN
       CALL CHKSW       ;;20STEP
       MOVF MODE,W
       GOTO MODE_TBL            ;根據抓到的MODE來跳轉什麼MODE
MODE0                           ;一般都執行MODE0
       MOVLW 16
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40
MODE1
       MOVLW 17
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40
MODE2
       MOVLW 18
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40
MODE3
       MOVLW 19
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40
MODE4
       MOVLW 20
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40
MODE5
       MOVLW 21
       MOVWF RAND_CNT
       CLRF COUNT
       GOTO MODE40

MODE40     ;;UP 20+12
       MOVF COUNT,W
       BTFSC PSW,Z
       GOTO MODE41

MODE41
       NOP
       MOVF RAND_CNT,W          ;RAND_CNT在MODE0被設為16
       CALL RAND_TBL   ;6
       MOVWF R0                 ;暫存於R0
       INCF RAND_CNT
       MOVLW 15
       SUBWF RAND_CNT,W
       BTFSC PSW,C
       CLRF RAND_CNT
       MOVF R0,W
       ANDLW 0FH
       MOVWF COUNT
       SWAPF R0,W
       ANDLW 0FH
       MOVWF DUTY
       GOTO DUTY_TBL
DUTY0    ;; UP30;;H 4.6uS L 455.4uS A 460uS
       CALL CODEOUT
       BCF PORTB,PUS
       NOP
       MOVLW 3
       CALL DLYUX
       BCF PORTB,PUS
       MOVLW 4
       CALL DLY100X
       MOVLW 39
       CALL DLYUX
       MOVLW 9
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN
;;UP 32+30;14.4US
DUTY1        ;;H 4.6uS L 455.4uS A 460uS    <==%1
       CALL CODEOUT;12
       BSF PORTB,PUS
       NOP
       MOVLW 3
       CALL DLYUX

       BCF PORTB,PUS
       MOVLW 4
       CALL DLY100X  ;401
       MOVLW 27
       CALL DLYUX
       MOVLW 9
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN

DUTY2        ;;H 12.8 L 627.2  A 640      <==2%
       CALL CODEOUT
       BSF PORTB,PUS
       NOP
       NOP
       MOVLW 11
       CALL DLYUX
       BCF PORTB,PUS
       MOVLW 5
       CALL DLY100X
       MOVLW 98
       CALL DLYUX
       NOP
       NOP
       NOP
       NOP


       MOVLW 13
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN

DUTY3         ;;H 260 L 6240  A6500   <==4%
       CALL CODEOUT
       BSF PORTB,PUS
       MOVLW 99
       CALL DLYUX
       MOVLW 158
       CALL DLYUX
       NOP
       NOP
       BCF PORTB,PUS
       MOVLW 62
       CALL DLY100X
       MOVLW 12
       CALL DLYUX
       NOP
       NOP
       NOP
       MOVLW 130
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN

DUTY4        ;;H 9uS L 591uS A 600uS    <==%1.5
       CALL CODEOUT;12
       BSF PORTB,PUS
       NOP
       NOP
       NOP
       MOVLW 7
       CALL DLYUX

       BCF PORTB,PUS
       MOVLW 5
       CALL DLY100X
       MOVLW 67
       CALL DLYUX
       MOVLW 11
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN
DUTY5        ;; H 25.6 L 827.8  A853.4      <==3%
       CALL CODEOUT ;12
       BSF PORTB,PUS
       NOP
       MOVLW 24
       CALL DLYUX
       BCF PORTB,PUS
       MOVLW 7
       CALL DLY100X
       MOVLW 99
       CALL DLYUX
       NOP
       NOP

       MOVLW 17
       ADDWF SWTIME
       BTFSC PSW,C
       BSF FLAGA,KEYBO_F
       NOP
       GOTO MAIN


        ORG 7FFH
        GOTO INIT




       END

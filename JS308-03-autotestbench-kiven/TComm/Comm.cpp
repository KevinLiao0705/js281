//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Comm.h"
#pragma package(smart_init)
//---------------------------------------------------------------------------
// ValidCtrCheck is used to assure that the components created do not have
// any pure virtual functions.
//

static inline void ValidCtrCheck(TComm *)
{
        new TComm(NULL);
}
//---------------------------------------------------------------------------
__fastcall TComm::TComm(TComponent* Owner)
        : TComponent(Owner)
{

     CommTimer= new TTimer(this);
     CommTimer->Enabled=false;
     CommTimer->Interval =10;
     CommTimer->OnTimer =ProcTimer;
     hComm = 0;        //通訊埠Handle先清空
     FPortOpen =False;
     FCommPort = pnCOM1; //預設COM1
     FBaudRate = br9600;   //9600bps
     FHwHandShaking = hhNone; //不啟動硬體流量管制
     FSwHandShaking = shNone; //不啟動軟體流量管制
     FDataBits = DB8;  //資料位元數=8
     FParity = None;   //不作同位檢查
     FStopBits = SB1;   //停止位元數=1
     FInputLen=0;  //預設是一次指令全部讀取
     FDTR=FRTS=false;

}
//---------------------------------------------------------------------------
namespace Comm
{
        void __fastcall PACKAGE Register()
        {
                 TComponentClass classes[1] = {__classid(TComm)};
                 RegisterComponents("System", classes, 0);
        }
}
//---------------------------------------------------------------------------
void TComm::OpenComm(void)
{
   HANDLE hNewCommFile;
   String  ComStr;
   char *COMNo;
     ComStr = "COM" + IntToStr(1+FCommPort);
     hNewCommFile = CreateFile(  ComStr.c_str(),
                                 GENERIC_READ | GENERIC_WRITE,
                                 0, //not shared
                                 NULL, //no security
                                 OPEN_EXISTING,
                                 0,//No Overlapped
                                 NULL //template
                                 );

     if (hNewCommFile == INVALID_HANDLE_VALUE)
        ShowMessage("Error opening serial port");
        //raise Exception.Create( "Error opening serial port" );

     if (!SetupComm( hNewCommFile, INPUTBUFFERSIZE, INPUTBUFFERSIZE ))
       {
           CloseHandle( hComm );
           ShowMessage( "Cannot setup comm buffer" );
       }
     // It is ok to continue.
     hComm = hNewCommFile;
     // 清除湲衝區
     PurgeComm( hComm, PURGE_TXABORT | PURGE_RXABORT |
                           PURGE_TXCLEAR | PURGE_RXCLEAR ) ;
     // 通訊埠組態
     _SetCommState();
     FDTR = true;
     SetDTRStatus(FDTR);
     SetRTSStatus(FRTS);
     FPortOpen=True;
     CommTimer->Enabled=true;
}

//---------------------------------------------------------------------------
void TComm::_SetCommState(void)
{
   DCB dcb;
   DWORD  tmpValue;
     //取得串列埠設定
   GetCommState( hComm, &dcb );
    //變更傳輸速率
     dcb.BaudRate = FBaudRate;
     dcb.fBinary  = 1; //必須指定為1
     dcb.Parity =  (unsigned char)FParity ;//Parity的指定
     FParityCheck=false;
     if (FParity!=0)
        FParityCheck=true;
     if (FParityCheck)
         dcb.fParity = (unsigned long)dcb_ParityCheck;          // Enable parity check
     // 設定硬體流量管制
     switch (FHwHandShaking){
      case hhNone:
           dcb.fRtsControl=0;
           break;
      case hhNoneRTSON:
          dcb.fRtsControl = RTS_CONTROL_ENABLE; //dcb_RtsControlEnable;
          break;
      case hhRTSCTS:
           dcb.fRtsControl = RTS_CONTROL_HANDSHAKE;//dcb_RtsControlHandShake;
           dcb.fOutxCtsFlow = 1; //dcb_OutxCtsFlow;
           break;
     }
     //設定軟體流量管制
     if (FSwHandShaking!=shNone)
     {
           dcb.fOutX = 1; //dcb_OutX;
           dcb.fInX  = 1; //dcb_InX;
     }
     //設定資料位元數
     dcb.ByteSize = FDataBits  + 5;
     //設定停止位元數
     dcb.StopBits =  FStopBits ;
     //將設定寫入
     SetCommState( hComm, &dcb );

}

//---------- 元件用的計時器事件  -----------------//
void __fastcall TComm::ProcTimer(TObject *Sender)
{
   DWORD     tmpValue;
   DWORD     dwCommError;
   COMSTAT   CS;
    if (hComm==0) return;
    //若設定讀取的字元數，檢查並引發事件
     ClearCommError(hComm,&dwCommError,&CS);  //取得狀態
     FCommError = dwCommError; //錯誤數值
    if (FRThreshold>0)
     if (CS.cbInQue >=(DWORD)FRThreshold)   ReceiveData();
    GetModemState();
//    EventProcess();
    Application->ProcessMessages(); //看有無其他的指令需執行，以免鎖住
    //檢查線路狀態是否發生改變，若改變則引發事件
    tmpValue=FCommEvent;
    if (tmpValue!=0)  ModemStateChange(tmpValue);
     Application->ProcessMessages(); //看有無其他的指令需執行，以免鎖住
    //若發生錯誤，則引發錯誤
    tmpValue=FCommError;
    if (tmpValue!=0)  ReceiveError(tmpValue);
     Application->ProcessMessages(); //看有無其他的指令需執行，以免鎖住
}


//------------------- 線路狀態偵測函式 ----------------//
void __fastcall TComm::GetModemState(void)
{
 DWORD  dwModemState;
    if (hComm==0)
      ShowMessage("COM Port is not opened yet!");
     if (GetCommModemStatus(hComm, &dwModemState ))
      {
       if (dwModemState & MS_RLSD_ON)
        {
          if (!FCDHolding) FCommEvent=FCommEvent+EV_RLSD;
          FCDHolding=true;
        }
       else
       {
          if (FCDHolding)  FCommEvent=FCommEvent-EV_RLSD;
          FCDHolding=false;
       }
       if (dwModemState & MS_DSR_ON)
        {
          if (!FDSRHolding) FCommEvent=FCommEvent+EV_DSR;
          FDSRHolding=true;
        }
       else
        {
          if (FDSRHolding) FCommEvent=FCommEvent-EV_DSR;
          FDSRHolding=false;
        }
      if (dwModemState & MS_RING_ON)
       {
          if (!FRIHolding) FCommEvent=FCommEvent+EV_RING;
          FRIHolding=true;
        }
       else
        {
          if (FRIHolding) FCommEvent=FCommEvent-EV_RING;
          FRIHolding=false;
        }
      if (dwModemState & MS_CTS_ON)
        {
          if (!FCTSHolding) FCommEvent=FCommEvent+EV_CTS;
          FCTSHolding=true;
        }
       else
        {
          if (FCTSHolding) FCommEvent=FCommEvent-EV_CTS;
          FCTSHolding=false;
        }
      } // GetCommModem Loop
}

//---------------- Receive Data ---------------------//
void __fastcall TComm::ReceiveData(void)
{
  if (FOnReceiveData)  FOnReceiveData(this);
}

//----------------- Modem State Change ------------//
void __fastcall TComm::ModemStateChange(DWORD ModemEvent)
{
     if (FOnModemStateChange) FOnModemStateChange( this, ModemEvent );
}

//----------------  Receive Error ---------------//
void __fastcall TComm::ReceiveError(DWORD EvtMask)
{
       if (FOnReceiveError) FOnReceiveError( this, EvtMask );
}
//-----------------  Change Port --------------//
void __fastcall TComm::SetCommPort(TComPortNumber Port)
{
 if (Port==FCommPort) return;
 FCommPort = Port;
}

//----------------  設定速率 ----------------//
void __fastcall TComm::SetBaudRate(TBaudRate Rate)
{
     if (Rate == FBaudRate) return;
     FBaudRate = Rate;
     if (hComm != 0)  _SetCommState();
}
//----------------  硬體交握 ----------------//
THwHandShaking __fastcall TComm::GetHwHandShaking(void)
{
 return(FHwHandShaking);
}

void __fastcall TComm::SetHwHandShaking(THwHandShaking c )
{
     if (c == FHwHandShaking) return;
     FHwHandShaking = c;
     if (hComm != 0)  _SetCommState();

}
//----------------  軟體交握 ----------------//
TSwHandShaking __fastcall TComm::GetSwHandShaking(void)
{
  return(FSwHandShaking);
}

void __fastcall TComm::SetSwHandShaking(TSwHandShaking c )
{
     if (c == FSwHandShaking)  return;
     FSwHandShaking = c;
     if (hComm != 0) _SetCommState();
}
//----------------  資料位元數 ----------------//
void __fastcall TComm::SetDataBits(TDataBits Size  )
{
     if (Size == FDataBits) return;
     FDataBits = Size;
     if (hComm != 0) _SetCommState();
}
//----------------  極性檢查 ----------------//
void __fastcall TComm::SetParity(TParity p  )
{
     if (p == FParity) return;
     FParity = p;
     if (hComm != 0) _SetCommState();
}
//----------------  停止位元 ----------------//
void __fastcall TComm::SetStopBits(TStopBits Bits  )
{
     if (Bits == FStopBits) return;
     FStopBits = Bits;
     if (hComm != 0) _SetCommState();
}
//----------------  用來清除Buffer ----------------//
void __fastcall TComm::SetInDataCount(DWORD StrNo)
{
   if (StrNo!=0) return;
   PurgeComm(hComm, PURGE_RXCLEAR);  // 清除COM 資料
}
//----------------  接收門檻 ----------------//
void __fastcall TComm::SetRThreshold(int RTNo)
{
  FRThreshold=RTNo;
}
//----------------  開始通訊埠 ----------------//
void __fastcall TComm::SetPortOpen(bool b)
{
  CommTimer->Enabled=false;
  if (b)  //若指定開啟通訊埠，則…
  {
   if (FPortOpen)
   {
     ShowMessage("COM Port has been opened!");
     return;
   } //FportOpen loop
   OpenComm(); //開啟通訊埠
   return;
  } //b loop
  CloseComm();

}
//----------------  DTR狀態 ----------------//
bool __fastcall TComm::GetDTRStatus()
{
 return(FDTR);
}

void __fastcall TComm::SetDTRStatus(bool b)
{
  FDTR=b;
  if (hComm==0) return;
  if (b)
   EscapeCommFunction(hComm,SETDTR); //將DTR升至高電位
  else
   EscapeCommFunction(hComm,CLRDTR);//將DTR降至低電位
}
//----------------  RTS狀態 ----------------//
bool __fastcall TComm::GetRTSStatus()
{
 return(FRTS);
}

void __fastcall TComm::SetRTSStatus(bool b)
{
  FRTS=b;
  if (hComm==0) return;
  if (b)
   EscapeCommFunction(hComm,SETRTS); //將RTS升至高電位
  else
   EscapeCommFunction(hComm,CLRRTS);//將RTS降至低電位
}
//----------------  讀取資料函式 ----------------//
void __fastcall TComm::ReadProcess(void)
{
   DWORD     nBytesRead,dwCommError,i,ReadLen;
   COMSTAT  CS;
     //使用ClearCommError得知有多少的資料在緩衝區中
     //亦一併得知錯誤種類
     ClearCommError(hComm,&dwCommError,&CS);  //取得狀態
     FCommError=dwCommError; //錯誤數值
     if (CS.cbInQue !=0)  //若緩衝區有資料，則讀取
     {
       if (InputLen==0)  //指定讀取的資料數
         ReadLen=CS.cbInQue;
       else
         ReadLen=InputLen;
       if (CS.cbInQue > sizeof(szInputBuffer))
         PurgeComm(hComm, PURGE_RXCLEAR);  // 清除COM 資料
       else
         {
           //讀取資料

           if (ReadFile(hComm, szInputBuffer,ReadLen,&nBytesRead,NULL)) // 接收COM 的資料
           {
             //取出資料
             //FInputData=copy(szInputBuffer,1,ReadLen);
             FInputData=AnsiString(szInputBuffer,(unsigned int)ReadLen);
//             for (i=0;i<ReadLen;i++)
//               FInputData[i]= (int)szInputBuffer[i];
             //設定位元組動態陣列的長度
             FInputByteData.Length =ReadLen;
             //SetLength(FInputByteData,ReadLen);
             //將資料搬到陣列中
               for (i=0 ;i<ReadLen;i++)
                FInputByteData[i]=szInputBuffer[i];
           }  //ReadFile Loop
         }//else Loop
     } //cs.binQue Loop

}
//----------------  事件偵測 ----------------//
void __fastcall TComm::EventProcess(void)
{

}
//----------------  關閉通訊埠函式 ----------------//
void __fastcall TComm::CloseComm(void)
{
     if (hComm == 0) return;
     // 實際關閉通訊埠
     CloseHandle( hComm );
     FPortOpen = false;
     hComm = 0;
}
//----------------  硬體線路狀態值讀取 ----------------//
int __fastcall  TComm::ReadCommEvent(void)
{
 return(FCommEvent);
}
//----------------  錯誤狀態值的讀取 ----------------//
int __fastcall  TComm::ReadCommError(void)
{
  return(FCommError);
}
//----------------  傳回收到的資料 ----------------//
String __fastcall  TComm::ReadInputData(void)
{
  if (hComm==0)
    ShowMessage("COM Port is not opened yet!");
  //決定每一次的指令要傳回多少的字元(以Byte為單位)
  ReadProcess();
  return(FInputData);
}
//----------------  讀取已收到的資料數量 ----------------//
int __fastcall  TComm::ReadInDataCount(void)
{
   COMSTAT CS;
   DWORD   dwCommError;
   ClearCommError(hComm,&dwCommError,&CS);  //取得狀態
   return(CS.cbInQue);
}
//----------------  取得CD線路狀態 ----------------//
bool __fastcall  TComm::ReadCDHolding(void)
{
   return(FCDHolding);
}
//----------------  取得DSR線路狀態 ----------------//
bool __fastcall  TComm::ReadDSRHolding(void)
{
  return(FDSRHolding);
}
//----------------  取得RI線路狀態 ----------------//
bool __fastcall  TComm::ReadRIHolding(void)
{
  return(FRIHolding);
}
//----------------  取得CTS線路狀態 ----------------//
bool __fastcall  TComm::ReadCTSHolding(void)
{
  return(FCTSHolding);
}
//---------------  字串指令輸出  -----------------//
bool    TComm::OutputString(String DataToWrite)
{
  DWORD lrc;
  Char  *tmpChar;
  if (hComm==0)
   {
     ShowMessage("COM Port is not opened yet!");
     return(false);
   }
   // 送出資料
   tmpChar=DataToWrite.c_str();
   if (WriteFile(hComm,tmpChar,DataToWrite.Length(), &lrc, NULL))
     return(true);
   return(false);


}
//---------------  字串位元組輸出 ---------------//
bool    TComm::OutputByte(const DynamicArray<byte> ByteData)
{
    DWORD  lrc,SendNum;
    int    i;
    byte   ch;
 if (hComm==0)
    {
     ShowMessage("COM Port is not opened yet!");
     return(false);
   }
      // 送出資料
  for (i=ByteData.Low;i<=ByteData.High ;i++)
    {
     ch = ByteData[i];
     WriteFile(hComm,&ch,1,&lrc,NULL);
    }
   return(true);
}
//---------------  輸入位元組讀取 --------------//
DynamicArray<byte>  TComm::ReadInputByte(void)
{
  int i;
  if (hComm==0)
    ShowMessage("COM Port is not opened yet!");
  ReadProcess();//執行讀取函式
  return(FInputByteData);//取得資料陣列的最高索引值

}
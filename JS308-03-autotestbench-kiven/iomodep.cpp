//---------------------------------------------------------------------------
//this is form5
#include <vcl.h>
#pragma hdrstop

#include "iomodep.h"

extern int in_mode[66];
extern int out_mode[66];
extern int in_opcnt;
extern int out_opcnt;
extern int txcnt;
extern int txbyte ;
extern char txdata[10];
extern char inputvo_tbl[];
extern char outputvo_tbl[];
extern DynamicArray<byte> btx;
extern char htoc_trans[16];


//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm5 *Form5;
//---------------------------------------------------------------------------
__fastcall TForm5::TForm5(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm5::Button1Click(TObject *Sender)
{
  if(Form5->Tag<256)
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=inputvo_tbl[Form5->Tag&0x00ff]+24;
    txdata[3]=0x03;
//    txbyte=4;
//    txcnt=0;
    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);

  }
  else
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=outputvo_tbl[Form5->Tag&0x00ff];
    txdata[3]=0x03;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);

  }
  Form5->Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm5::Button2Click(TObject *Sender)
{
  if(Form5->Tag<256)
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=inputvo_tbl[Form5->Tag&0x00ff]+24;
    txdata[3]=0x02;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }
  else
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=outputvo_tbl[Form5->Tag&0x00ff];
    txdata[3]=0x02;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);

  }
  Form5->Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm5::Button3Click(TObject *Sender)
{
  if(Form5->Tag<256)
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=inputvo_tbl[Form5->Tag&0x00ff]+24;
    txdata[3]=0x01;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }
  else
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=outputvo_tbl[Form5->Tag&0x00ff];
    txdata[3]=0x01;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }
  Form5->Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm5::Button4Click(TObject *Sender)
{
  if(Form5->Tag<256)
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=inputvo_tbl[Form5->Tag&0x00ff]+24;
    txdata[3]=0x00;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }
  else
  {
    txdata[0]=0x1a;
    txdata[1]=0xab;
    txdata[2]=outputvo_tbl[Form5->Tag&0x00ff];
    txdata[3]=0x00;

    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]='A';
    btx[4]='B';
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }
  Form5->Close();
}
//---------------------------------------------------------------------------

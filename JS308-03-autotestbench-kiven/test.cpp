//---------------------------------------------------------------------------
//this is form4
#include <vcl.h>
#pragma hdrstop

#include "test.h"
#include "main.h"

int tmod;
int timer_cnt;
int tested;
extern int ctoh(char ch);
extern int txcnt;
extern int txbyte ;
extern char txdata[10];
extern unsigned char inpbyte[20];
extern unsigned char inpbyteb[20];
extern unsigned char outbyte[20];
extern DynamicArray<byte> btx;
extern char tinp_str[][16];
extern shorte[100];
extern char bit_trans[8];
extern char tinp_v[];

int ChkAllInp(void);
int ChkResInp(void);
void ErrStop(void);
void ResInp(void);
void ErrPause(void);
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "Comm"
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
        : TForm(Owner)
{
  Memo3->Lines->LoadFromFile("txt.txt") ;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn1Click(TObject *Sender)
{
  Image1->Picture->LoadFromFile("c:\\bmp\\sort.bmp");
}
//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn10Click(TObject *Sender)
{
  Image1->Picture->LoadFromFile("c:\\bmp\\sort.bmp");
}
//---------------------------------------------------------------------------

void __fastcall TForm4::Timer1Timer(TObject *Sender)
{
  timer_cnt++;
  String s ;
  char cc[100];
  switch (timer_cnt)
  {
    case 1:
      Form1->Comm1->OutputString("@3C00");
      break;
    case 2:
      Memo1->Lines->Add("   All Input Off") ;
      if(ChkAllInp())
      {
        Memo1->Lines->Add("Test Error !!!!!!!!!!!") ;
        ResInp();
        ErrPause();
      }
      else
      {
        Memo1->Lines->Add("           ****************  Pass");
        ResInp();
        Form1->Comm1->OutputString(tinp_str[0]);
      }
      break;
    default:
      if(timer_cnt<=100)
      {
        ProgressBar1->Position=timer_cnt;
        Label4->Caption=IntToStr(timer_cnt)+"%";
        s=IntToStr(timer_cnt)+Memo3->Lines->Strings[timer_cnt-3]  ;
        Memo1->Lines->Add(s.c_str()) ;


        if(ChkResInp()!=1)
        {
          if(timer_cnt<=21 && timer_cnt >=16)
          {
            Memo1->Lines->Add("           ****************  Pass");
            ResInp();
            Form1->Comm1->OutputString(tinp_str[timer_cnt-2]);
          }
          else
          {
            Memo1->Lines->Add("Test Error !!!!!!!!!!!") ;
            ResInp();
            Form1->Comm1->OutputString(tinp_str[timer_cnt-2]);
            ErrPause();
          }
        }
        else
        {
          if(shorte[0]==tinp_v[timer_cnt-3])
          {
            Memo1->Lines->Add("           ****************  Pass");
            ResInp();
            Form1->Comm1->OutputString(tinp_str[timer_cnt-2]);
          }
          else
          {
            Memo1->Lines->Add("Test Error !!!!!!!!!!!") ;
            ResInp();
            Form1->Comm1->OutputString(tinp_str[timer_cnt-2]);
            ErrPause();
          }
        }
      }
  }
}

//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn5Click(TObject *Sender)
{
  if(tmod==0)
  {
    Timer1->Enabled=true;
    BitBtn6->Enabled=false;
    BitBtn7->Enabled=false;
    BitBtn8->Enabled=false;
    BitBtn9->Enabled=false;
    BitBtn2->Enabled=true;
    BitBtn4->Enabled=true;
    BitBtn10->Enabled=false;
    ProgressBar1->Position=0;

    Memo1->Text="        Begin Test Input       ";
    Form1->Comm1->OutputString("@2B01");//test on
    tmod=1;
  }
}
//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn4Click(TObject *Sender)
{
  Timer1->Enabled=false;
  BitBtn3->Enabled=true;
  BitBtn4->Enabled=false;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn3Click(TObject *Sender)
{
  Timer1->Enabled=true;
  BitBtn3->Enabled=false;
  BitBtn4->Enabled=true;
}
//---------------------------------------------------------------------------

void __fastcall TForm4::BitBtn2Click(TObject *Sender)
{
    Timer1->Enabled=false;
    timer_cnt=0;
    BitBtn6->Enabled=true;
    BitBtn7->Enabled=true;
    BitBtn8->Enabled=true;
    BitBtn9->Enabled=true;
    BitBtn2->Enabled=false;
    BitBtn3->Enabled=false;
    BitBtn4->Enabled=false;
    tmod=0;
    tested=1;
    BitBtn10->Enabled=true;
}
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------

void __fastcall TForm4::Button3Click(TObject *Sender)
{
  Memo1->Text="";
}
//---------------------------------------------------------------------------


int ChkAllInp(void)
{
  int errf=0;
  if(inpbyte[0]!=0xff)
    errf=1;
  if(inpbyte[1]!=0xff)
    errf=1;
  if(inpbyte[2]!=0x81)
    errf=1;
  if(inpbyte[3]!=0xff)
    errf=1;
  if(inpbyte[4]!=0xff)
    errf=1;
  if(inpbyte[5]!=0xff)
    errf=1;
  if(inpbyte[6]!=0xff)
    errf=1;
  if(inpbyte[7]!=0xff)
    errf=1;
  if(inpbyte[8]!=0xff)
    errf=1;
  if(inpbyte[9]!=0xff)
    errf=1;
  if(inpbyte[10]!=0xff)
    errf=1;
  return errf;
}

void ResInp(void)
{
  int i;
  for(i=0;i<11;i++)
    inpbyteb[i]=inpbyte[i] ;
}



int ChkResInp()
{
  int i,j,err=0;
  for(i=0;i<11;i++)
    for(j=0;j<8;j++)
  {
     if((inpbyteb[i] & bit_trans[j]) == (inpbyte[i] & bit_trans[j]))
     {
     }
     else
     {
       shorte[err]=i*8+j;
       err++;
     }
  }
  return err;
}


void ErrPause(void)
{
  Form4->Timer1->Enabled=false;
  Form4->BitBtn3->Enabled=true;
  Form4->BitBtn4->Enabled=false;
}

void ErrStop(void)
{
    Form4->Timer1->Enabled=false;
    timer_cnt=0;
    Form4->BitBtn6->Enabled=true;
    Form4->BitBtn7->Enabled=true;
    Form4->BitBtn8->Enabled=true;
    Form4->BitBtn9->Enabled=true;
    Form4->BitBtn2->Enabled=false;
    Form4->BitBtn3->Enabled=false;
    Form4->BitBtn4->Enabled=false;
    tmod=0;
    tested=1;
    Form4->BitBtn10->Enabled=true;
}

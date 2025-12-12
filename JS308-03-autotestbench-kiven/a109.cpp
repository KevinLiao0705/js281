//---------------------------------------------------------------------------
//this is form6
#include <vcl.h>
#pragma hdrstop

#include "a109.h"
#include "main.h"
#include "stdio.h"

TEdit *edit[48];
TPanel *desc[16];
extern char a109_n[][50];
extern char a109_si[][10];
extern int txcnt;
extern int txbyte ;
extern char txdata[10];
extern int a109_s[];
extern int a109_v[];
extern DynamicArray<byte> btx;
extern char htoc_trans[16];


//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "Comm"
#pragma resource "*.dfm"
TForm6 *Form6;
//---------------------------------------------------------------------------
__fastcall TForm6::TForm6(TComponent* Owner)
        : TForm(Owner)
{
  int i;
  edit[0]=Edit1;
  edit[1]=Edit2;
  edit[2]=Edit3;
  edit[3]=Edit4;
  edit[4]=Edit5;
  edit[5]=Edit6;
  edit[6]=Edit7;
  edit[7]=Edit8;
  edit[8]=Edit9;
  edit[9]=Edit10;
  edit[10]=Edit11;
  edit[11]=Edit12;
  edit[12]=Edit13;
  edit[13]=Edit14;
  edit[14]=Edit15;
  edit[15]=Edit16;
  edit[16]=Edit17;
  edit[17]=Edit18;
  edit[18]=Edit19;
  edit[19]=Edit20;
  edit[20]=Edit21;
  edit[21]=Edit22;
  edit[22]=Edit23;
  edit[23]=Edit24;
  edit[24]=Edit25;
  edit[25]=Edit26;
  edit[26]=Edit27;
  edit[27]=Edit28;
  edit[28]=Edit29;
  edit[29]=Edit30;
  edit[30]=Edit31;
  edit[31]=Edit32;
  edit[32]=Edit33;
  edit[33]=Edit34;
  edit[34]=Edit35;
  edit[35]=Edit36;
  edit[36]=Edit37;
  edit[37]=Edit38;
  edit[38]=Edit39;
  edit[39]=Edit40;
  edit[40]=Edit41;
  edit[41]=Edit42;
  edit[42]=Edit43;
  edit[43]=Edit44;
  edit[44]=Edit45;
  edit[45]=Edit46;
  edit[46]=Edit47;
  edit[47]=Edit48;

  desc[0]=Panel1;
  desc[1]=Panel2;
  desc[2]=Panel3;
  desc[3]=Panel4;
  desc[4]=Panel5;
  desc[5]=Panel6;
  desc[6]=Panel7;
  desc[7]=Panel8;
  desc[8]=Panel9;
  desc[9]=Panel10;
  desc[10]=Panel11;
  desc[11]=Panel12;
  desc[12]=Panel13;
  desc[13]=Panel14;
  desc[14]=Panel15;
  desc[15]=Panel16;

  for(i=1;i<16;i++)
  {
    edit[i]->Tag=i;
    edit[i]->OnKeyPress=TForm6::Edit1KeyPress;
  }

}
//---------------------------------------------------------------------------

void __fastcall TForm6::FormShow(TObject *Sender)
{
  a109_cnt=0;
  Form1->Comm1->OutputString("@3C05");
  a109_desc(a109_cnt);
//  a109_vp(a109_cnt);
//  a109_sp(a109_cnt);
}
//---------------------------------------------------------------------------

void TForm6::a109_desc(int vcnt)
{
  int i;
  for(i=0;i<16;i++)
  {
    desc[i]->Caption=a109_n[vcnt*16+i];
    edit[32+i]->Text=a109_si[vcnt*16+i];
  }
  Label21->Caption=vcnt+1;
}


void TForm6::a109_sp(int vcnt)
{
  int i;
  float j;
  char str[20];


  if(vcnt==2)
  {
    for(i=0;i<16;i++)
    {
      edit[i]->Text=a109_s[vcnt*16+i];
    }
  }
  else

  {

    for(i=0;i<16;i++)
    {

//      a109_s[vcnt*16+i]=2058;
      j=(a109_s[vcnt*16+i]-2048)/204.8;
      sprintf(str,"%2.2f",j);
      edit[i]->Text=str;
    }
  }
}


void TForm6::a109_vp(int vcnt)
{
  int i;
  float j;
  char str[20];
  if(vcnt==2)
  {
    for(i=0;i<16;i++)
    {
      edit[i+16]->Text=a109_v[vcnt*16+i];
    }
  }
  else
  {
    for(i=0;i<16;i++)
    {
      j=(a109_v[vcnt*16+i]-2048)/204.8;
      sprintf(str,"%2.2f",j);
      edit[i+16]->Text=str;
    }
  }
}


void __fastcall TForm6::Button1Click(TObject *Sender)
{
  a109_cnt++;
  if(a109_cnt>=3)
    a109_cnt=0;
  if(a109_cnt==0)
    Form1->Comm1->OutputString("@3C05");
  if(a109_cnt==1)
    Form1->Comm1->OutputString("@3C06");
  if(a109_cnt==2)
    Form1->Comm1->OutputString("@3C07");
  a109_desc(a109_cnt);
//  a109_vp(a109_cnt);
//  a109_sp(a109_cnt);

}
//---------------------------------------------------------------------------
void __fastcall TForm6::Button2Click(TObject *Sender)
{
  Form6->Close();
}
//---------------------------------------------------------------------------


void __fastcall TForm6::Edit1KeyPress(TObject *Sender, char &Key)
{
  int i,l;
  double df;
  TEdit *ed=(TEdit *)Sender;
  if(Key==13)
  {
    if(a109_cnt==2)
    {
      df=ed->Text.ToDouble();
      l=df ;
    }
    else
    {
      df=ed->Text.ToDouble();
      df=(df*2048.0)/10.0+2048.0;
      l=df;
    }

//    txbyte=4;
//    txcnt=0;

    i=a109_cnt*16+ed->Tag;
    txdata[0]=0x1a;
    if(a109_cnt==2)
      txdata[1]=i+8;
    else
      txdata[1]=i;
    txdata[2]=l%256;
    txdata[3]=l/256;
    btx.Length=9;
    btx[0]='Q';
    btx[1]='1';
    btx[2]='A';
    btx[3]=htoc_trans[txdata[1]>>4];
    btx[4]=htoc_trans[txdata[1]&0x0f];
    btx[5]=htoc_trans[txdata[2]>>4];
    btx[6]=htoc_trans[txdata[2]&0x0f];
    btx[7]=htoc_trans[txdata[3]>>4];
    btx[8]=htoc_trans[txdata[3]&0x0f];
    Form1->Comm1->OutputByte(btx);
  }

}
//---------------------------------------------------------------------------



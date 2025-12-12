#include <graphics.h>
#define X_MAX 1024.0
#define Y_MAX 1024.0
float hor_rat,vert_rat,max_x,max_y;

void initg()
{
  int driver,mode;
  detectgraph(&driver,&mode);
  initgraph(&driver,&mode,"d:\\tc\\bgi");
  max_x=getmaxx();
  max_y=getmaxy();
  hor_rat=(max_x+1)/X_MAX;
  vert_rat=(max_y+1)/Y_MAX;
}

int ix(int x)
  {
  int xx;
  xx=((int)(x*hor_rat));
  return xx;
  }

int iy(int y)
  {
  int yy;
  yy=((int)(y*vert_rat));
  return yy;
  }

void gline(int x0,int y0,int x1,int y1)
  {
  line(ix(x0),iy(y0),ix(x1),iy(y1));
  }
void gbar(int x0,int y0,int x1,int y1)
  {
  bar(ix(x0),iy(y0),ix(x1),iy(y1));
  }
void gmoveto(int x0,int y0)
  {
  moveto(ix(x0),iy(y0));
  }
void glinerel(int x0,int y0)
  {
  linerel(ix(x0),iy(y0));
  }
void disp_icon(int xl,int yl,int xr,int yr,int back_color,
	       int font_color,char *str,int frame,int strx,int stry)
  {
    if(frame)
    {
      setcolor(4);
      setlinestyle(0,0,1);
      gline(xl,yl,xr,yl);
      gline(xl,yl,xl,yr);
      gline(xl,yr,xr,yr);
      gline(xr,yl,xr,yr);
    }
    setfillstyle(SOLID_FILL,back_color);
    gbar(xl+1,yl+1,xr-1,yr-1);
    setcolor(font_color);
    outtextxy(xl+strx,yl+stry,str);
  }
void dicon_1(char *str,int frame)
{
  int x,y;
  x=20;
  y=0;
  settextstyle(0,0,3);
  disp_icon(10+x,15+y,140+x,45+y,0,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(145+x,28+y,"KV");
    outtextxy(56+x,50+y,"BEAN");
    outtextxy(46+x,60+y,"VOLTAGE");
  }
}
void dicon_2(char *str,int frame)
{
  int x,y;
  x=190;
  y=0;
  settextstyle(0,0,3);
  disp_icon(10+x,15+y,140+x,45+y,0,10,str,1,20,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(145+x,28+y,"KV");
    outtextxy(58+x,50+y,"COLL.");
    outtextxy(48+x,60+y,"VOLTAGE");
  }
}
void dicon_3(char *str,int frame)
{
  int x,y;
  x=20;
  y=-30;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,20,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"V");
    outtextxy(48+x,145+y,"REG.");
    outtextxy(34+x,155+y,"VOLTAGE");
  }
}

void dicon_4(char *str,int frame)
{
  int x,y;
  x=485;
  y=40;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"V");
    outtextxy(11+x,145+y,"HVPS INVERTER");
    outtextxy(34+x,155+y,"VOLTAGE");
  }
}

void dicon_5(char *str,int frame)
{
  int x,y;
  x=175;
  y=40;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"V");
    outtextxy(30+x,145+y,"SOLENOID");
    outtextxy(34+x,155+y,"VOLTAGE");
  }
}
void dicon_6(char *str,int frame)
{
  int x,y;
  x=330;
  y=40;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,20,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"KV");
    outtextxy(34+x,145+y,"VAC-ION");
    outtextxy(34+x,155+y,"VOLTAGE");
  }
}
void dicon_7(char *str,int frame)
{
  int x,y;
  x=20;
  y=40;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,20,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"A");
    outtextxy(28+x,145+y,"PEAK BEAN");
    outtextxy(34+x,155+y,"CURRENT");
  }
}
void dicon_8(char *str,int frame)
{
  int x,y;
  x=485;
  y=110;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(2,0,4);
    outtextxy(120+x,125+y,"A");
    outtextxy(11+x,145+y,"HVPS INVERTER");
    outtextxy(34+x,155+y,"CURRENT");
  }
}

void dicon_9(char *str,int frame)
{
  int x,y;
  x=175;
  y=110;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,15,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"A");
    outtextxy(30+x,145+y,"SOLENOID");
    outtextxy(34+x,155+y,"CURRENT");
  }
}
void dicon_10(char *str,int frame)
{
  int x,y;
  x=330;
  y=110;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,20,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"uA");
    outtextxy(34+x,145+y,"VAC-ION");
    outtextxy(34+x,155+y,"CURRENT");
  }
}
void dicon_11(char *str,int frame)
{
  int x,y;
  x=20;
  y=110;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,115+x,140+y,0,10,str,1,15,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(120+x,125+y,"A");
    outtextxy(28+x,145+y,"PEAK BODY");
    outtextxy(34+x,155+y,"CURRENT");
  }
}

void dicon_12(char *str,int frame)
{
  int x,y;
  x=150;
  y=-30;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,12,10,str,1,15,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(43+x,145+y,"+5V");
  }
}
void dicon_13(char *str,int frame)
{
  int x,y;
  x=267;
  y=-30;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,12,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(39+x,145+y,"+15V");
  }
}
void dicon_14(char *str,int frame)
{
  int x,y;
  x=384;
  y=-30;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,12,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(39+x,145+y,"-5V");
  }
}
void dicon_15(char *str,int frame)
{
  int x,y;
  x=501;
  y=-30;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,12,10,str,1,6,5);
  if (frame)
  {
    setcolor(15);
    settextstyle(0,0,1);
    outtextxy(39+x,145+y,"+25V");
  }
}
void dicon_16(char *str,int frame)
{
  int x,y;
  x=384;
  y=-96;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,14,0,str,1,16,5);
}
void dicon_17(char *str,int frame)
{
  int x,y;
  x=501;
  y=-96;
  settextstyle(0,0,2);
  disp_icon(10+x,115+y,100+x,140+y,14,0,str,1,16,5);
}
void diled_1()
{
  int x,y,z;
  x=40;
  y=320;
  z=44;
  setfillstyle(SOLID_FILL,2);
  setcolor(0);
  arc(x,y,0,360,10);
  floodfill(x,y,0);
  arc(x+z,y,0,360,10);
  floodfill(x+z,y,0);
  arc(x+2*z,y,0,360,10);
  floodfill(x+2*z,y,0);
  arc(x+3*z,y,0,360,10);
  floodfill(x+3*z,y,0);
  arc(x+4*z,y,0,360,10);
  floodfill(x+4*z,y,0);
  setfillstyle(SOLID_FILL,12);
  arc(x,y+60,0,360,10);
  floodfill(x,y+60,0);
  arc(x+1.5*z,y+60,0,360,10);
  floodfill(x+1.5*z,y+60,0);
  arc(x+3.5*z,y+60,0,360,10);
  floodfill(x+3.5*z,y+60,0);

}


void diled_2()
{
  int x,y,z;
  x=432;
  y=320;
  z=44;
  setfillstyle(SOLID_FILL,4);
  setcolor(0);
  arc(x,y,0,360,10);
  floodfill(x,y,0);
  arc(x+z,y,0,360,10);
  floodfill(x+z,y,0);
  arc(x+2*z,y,0,360,10);
  floodfill(x+2*z,y,0);
  arc(x+3*z,y,0,360,10);
  floodfill(x+3*z,y,0);
}

void diled_3()
{
  int x,y,z;
  x=410;
  y=380;
  z=44;
  setfillstyle(SOLID_FILL,2);
  setcolor(0);
  arc(x,y,0,360,10);
  floodfill(x,y,0);
  arc(x+z,y,0,360,10);
  floodfill(x+z,y,0);
  arc(x+2*z,y,0,360,10);
  floodfill(x+2*z,y,0);
  arc(x+3*z,y,0,360,10);
  floodfill(x+3*z,y,0);
  arc(x+4*z,y,0,360,10);
  floodfill(x+4*z,y,0);
}
void diled_4()
{
  int x,y,z;
  x=40;
  y=440;
  z=44;
  setfillstyle(SOLID_FILL,15);
  setcolor(0);
  arc(x,y,0,360,8);
  floodfill(x,y,0);
  arc(x+z,y,0,360,8);
  floodfill(x+z,y,0);
  arc(x+2*z,y,0,360,8);
  floodfill(x+2*z,y,0);
  arc(x+3*z,y,0,360,8);
  floodfill(x+3*z,y,0);
  arc(x+4*z,y,0,360,8);
  floodfill(x+4*z,y,0);
}
void diled_5()
{
  int x,y,z;
  x=366;
  y=440;
  z=44;
  setfillstyle(SOLID_FILL,15);
  setcolor(0);
  arc(x,y,0,360,8);
  floodfill(x,y,0);
  arc(x+z,y,0,360,8);
  floodfill(x+z,y,0);
  arc(x+2*z,y,0,360,8);
  floodfill(x+2*z,y,0);
  arc(x+3*z,y,0,360,8);
  floodfill(x+3*z,y,0);
  arc(x+4*z,y,0,360,8);
  floodfill(x+4*z,y,0);
  arc(x+5*z,y,0,360,8);
  floodfill(x+5*z,y,0);
}
void diled_6()
{
  setfillstyle(SOLID_FILL,15);
  setcolor(0);
  arc(291,440,0,360,8);
  floodfill(291,440,0);
}

void _cursor();
void sel_page();
void _background_attrib(int high_blink);
void _cpoke();
void _cpoke1();
void _spoke();
void _spoke1();
int _getbut();
void file_view();
//***************************************
int Mouse_reset(void);
void Mouse_on(void);
void Mouse_off(void);
void Mouse_data(MOUSE *);
void Mouse_setxy(int,int);
void Mouse_range(int,int,int,int);
void Mouse_speed(int);

int Mouse_reset(void)
{
  _AX = 0;
  geninterrupt (0x33);
  Mouse_setxy(0,0);
  return(abs(_AX));
}

void Mouse_on(void)
{
  _AX = 1;
  geninterrupt(0x33);
}

void Mouse_off(void)
{
   _AX = 2;
   geninterrupt (0x33);
}

int Get_Mouse(MOUSE *mouse)
{
	union REGS r;
	int buf;
	int xbuf;
	r.x.ax=3;
	int86(0x33,&r,&r);
	mouse->x = r.x.cx;
	mouse->y = r.x.dx;
	buf=r.x.bx;
	buf=buf&0003;
	xbuf=buf^mouse->button;
	xbuf=xbuf&0003;
	mouse->button=buf|(xbuf<<2);
	return xbuf;
}











int Mouse_dat3(MOUSE *mouse)
{
	union REGS r;
	int buf;
	r.x.ax=3;
	int86(0x33,&r,&r);
	mouse->x = r.x.cx;
	mouse->y = r.x.dx;
	buf=r.x.bx;
	buf=buf&0003;
	mouse->button=buf;
	return buf;
}
int Mouse_dat(void)
{
	union REGS r            ;
	r.x.ax=3                ;
	int86(0x33,&r,&r)       ;
	return (r.x.bx&0x0003)  ;
}
int Mouse_dat1(void)
{
	union REGS r            ;
	r.x.ax=3                ;
	int86(0x33,&r,&r)       ;
	return (r.x.bx&0x0003);
}

void Mouse_xy(MOUSE *mouse)
{
  union REGS r;
  r.x.ax=3;
  int86(0x33,&r,&r);
  mouse->x = r.x.cx;
  mouse->y = r.x.dx;
}
void Mouse_yrang(void)
{
  union REGS r;
  r.x.ax=8;
  r.x.cx=0;
  r.x.dx=200;
  int86(0x33,&r,&r);
  r.x.ax=7;
  r.x.cx=0;
  r.x.dx=639;
  int86(0x33,&r,&r);
}
void Mouse_xyrang(void)
{
  union REGS r;
  r.x.ax=8;
  r.x.cx=0;
  r.x.dx=80;
  int86(0x33,&r,&r);
  r.x.ax=7;
  r.x.cx=0;
  r.x.dx=24;
  int86(0x33,&r,&r);
}

void Mouse_setxy(int x,int y)
{
   union REGS r;
   r.x.ax=4;
   r.x.cx=x;
   r.x.dx=y;
   int86(0x33,&r,&r);
}

void Mouse_range(int x1,int y1,int x2,int y2)
{
  _AX=7;
  _CX=x1;
  _DX=x2;
  geninterrupt(0x33);

  _AX=8;
  _CX=y1;
  _DX=y2;
  geninterrupt(0x33);
}

void Mouse_speed(int speed)
{
  _AX=15;
  _CX=speed;
  _DX=speed;
  geninterrupt(0x33);
}

void exit1()
{
	union REGS r            ;
	r.h.ah=0x4c             ;
	int86(0x21,&r,&r);      ;
}
void _cursor(int start_line,int end_line)
{
	union REGS r            ;
	r.h.ah = 1              ;
	r.h.ch = start_line     ;
	r.h.cl = end_line       ;
	int86(0x10,&r,&r)       ;
}

void sel_page(int x)
{
	union REGS r            ;
	r.h.ah = 5      ;
	r.h.al=x                ;
	int86(0x10,&r,&r)       ;
}
//***************************************
void _background_attrib(int high_blink)
{
	union REGS r            ;
	r.h.ah = 0x10           ;
	r.h.al = 3              ;
	r.h.bl = high_blink     ;
	int86(0x10,&r,&r)       ;
}
//****************************************
char _color_peekb(int x,int y)
{
	int offset;
	char attrib;
	char buf;
	offset=2*(x-1+(y-1)*80)+1;
	attrib=peekb(MONITOR,offset);
	buf=attrib>>4;
	attrib=attrib<<4;
	attrib=buf|attrib;
	return attrib;
}
void _color_pokeb(char attrib,int x,int y)
{
	int offset;
	offset=2*(x-1+(y-1)*80)+1;
	pokeb(MONITOR,offset,attrib);
}

void _cpoke(unsigned char chr,int x,int y,int color,int attr,
		int back_color,int back_attr)
{
	int offset,attrib       ;
	attrib =((color+(attr<<3)+(back_color<<4)+(back_attr<<7))<<8);
	offset =2*(x-1+(y-1)*80)        ;
	poke(MONITOR,offset,attrib | chr)       ;
}
void _cpoke1(unsigned char chr,int x,int y,int color,int backcolor)
{
	int offset,attrib       ;
	attrib =(color+(backcolor<<4)<<8);
	offset =2*(x-1+(y-1)*80)        ;
	poke(MONITOR,offset,attrib | chr)       ;
}
//*****************************************
void _spoke(char *str,int x,int y,int color,int attr,
		int back_color,int back_attr)
{
	int offset,attrib       ;
	attrib = ((color+(attr<<3)+(back_color<<4)+(back_attr<<7))<<8) ;
	for(;*str!=NULL;str++,x++) {
	   offset = 2*(x-1+(y-1)*80)    ;
	   poke(MONITOR,offset,attrib | *str)    ;
     }
}
void _spoke1(char *str,int x,int y,int color,int back_color)
{
	int offset,attrib       ;
	attrib = (color+(back_color<<4)<<8) ;
	for(;*str!=NULL;str++,x++) {
	   offset = 2*(x-1+(y-1)*80)    ;
	   poke(MONITOR,offset,attrib | *str)    ;
     }
}
unsigned char _color_input(int x_n,int y_n,unsigned char color_now)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=11,i=0;a<=72;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
  for(i=0;i<16;i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,8,i+5,7,0,0,0);
    for(a=10,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,i+5,x,i);
      }
    }
   _spoke1("input color:",20,23,15,0);
   _spoke1(" now color ",35,24,color_now>>4,color_now&0x0f);
   gotoxy(34,23);
   x=34;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case CR:
		if(i==2)
		  break;
		str[i]='\0';
//		color_x=atoi(str);
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return (unsigned char)color_x;
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=57)&&key.ch[0]>=48)
		  goto text_out;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out;
		break;
	text_out:
		if(i==4)
		  {
		  x=34;i=2;
		  _cpoke1(' ',35,23,15,0);
		  }
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		gotoxy(x,23);
		break;
	}
    }
}
unsigned char _color_inputm(int x_n,int y_n,unsigned char color_now)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  int x_c;
  int y_c;
  char buf;
  int mou;
  MOUSE mouse;
  int yy_buf,xx_buf;
  char mouse_f=1;
  Mouse_off();
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=11,i=0;a<=72;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
  for(i=0;i<16;i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,8,i+5,7,0,0,0);
    for(a=10,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,i+5,x,i);
      }
    }
   _spoke1("input color:",20,23,15,0);
   _spoke1(" now color ",35,24,color_now>>4,color_now&0x0f);
   gotoxy(34,23);
   x=34;
   str[0]='0';
   str[1]='x';
   i=2;
   Mouse_on();
while(1)
    {
    while(!bioskey(1))
      {
      if(Mouse_dat())
	{
	if(!mouse_f)
	  {
	  mouse_f=1;
	  mou=Mouse_dat3(&mouse);
	  if(mou==1)
	    {
	    yy_buf=mouse.y/8+1;
	    xx_buf=mouse.x/8+1;
	    if(yy_buf>=5&&yy_buf<=20)
	      {
	      if(xx_buf>=10&&xx_buf<=73)
		{
		if(((xx_buf-9)%4))
		  {
		  x_c=(xx_buf-9)/4;
		  y_c=yy_buf-5;
		  x_c=x_c*16;
		  gotoxy(x_n,y_n);
		  y_c=y_c+x_c;
//		  return 1;
		  return (unsigned char)y_c;
		  }
		}
	      }
	    }
	  else
	    {
	    gotoxy(x_n,y_n);
	    return 0x7f;
	    }
	  }
	}
      else
	mouse_f=0;
      }

    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case CR:
		if(i==2)
		  break;
		str[i]='\0';
//		color_x=atoi(str);
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return (unsigned char)color_x;
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=57)&&key.ch[0]>=48)
		  goto text_out;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out;
		break;
	text_out:
		if(i==4)
		  {
		  x=34;i=2;
		  _cpoke1(' ',35,23,15,0);
		  }
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		gotoxy(x,23);
		break;
	}
    }
}

int _backcolor_input(int x_n,int y_n)
{
  char str[5];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=21,i=0;a<=50;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
    for(a=20,x=0;x<8;x++,a+=4)
      {
      _spoke1("AAA",a,5,x,0);
      }
   _spoke1("input backcolor:",20,23,15,0);
   gotoxy(38,23);
   x=38;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=55)&&key.ch[0]>=48)
		  goto text_out;
	}
    }
	text_out:
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		str[i]='\0';
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return color_x;

}
int _forcolor_input(int x_n,int y_n)
{
  char str[5];
  char dir[100];
  union KB key;
  int x,y,a,i,color_x;
  char s[10];
  for(y=1;y<=25;y++)
    for(x=1;x<=80;x++)
      _cpoke1(' ',x,y,15,0);
  for(a=10,i=0;i<16;a+=4,i++)
    {
    itoa(i,s,16);
    strupr(s);
    _spoke(s,a,4,7,0,0,0);
    }
    for(a=9,x=0;x<16;x++,a+=4)
      {
      _spoke1("AAA",a,5,x,0);
      }
   _spoke1("input frond color:",20,23,15,0);
   gotoxy(38,23);
   x=38;
   str[0]='0';
   str[1]='x';
   i=2;
while(1)
    {
    key.i=bioskey(0);
    if(key.ch[0])
      switch(key.ch[0])
	{
	case ESC:
		gotoxy(x_n,y_n);
		return 0x7f;
	default:
		if((key.ch[0]<=55)&&(key.ch[0]>=48))
		  goto text_out1;
		if((key.ch[0]<=70)&&key.ch[0]>=65)
		  goto text_out1;
		if((key.ch[0]<=102)&&key.ch[0]>=97)
		  goto text_out1;
		x=38;i=2;
		  _cpoke1(' ',35,23,15,0);
	}
    }
text_out1:
		_cpoke1(key.ch[0],x,23,15,0);
		str[i]=key.ch[0];
		x++;
		i++;
		str[i]='\0';
		sscanf(str,"%i",&color_x);
		gotoxy(x_n,y_n);
		return color_x;
}































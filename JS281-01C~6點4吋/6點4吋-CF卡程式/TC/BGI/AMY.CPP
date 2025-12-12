#include "fileh.h"
#include "file.h"
void main()
{
int i;
clrscr();
for(i=1;i<16;i++)
{
_spoke1("amy is a beautiful girl!",1,i,i,0);
_spoke1("amy is a beautiful girl!",40,i,0,i);
}
_cpoke1(' ',1,25,15,0);
getch();
}

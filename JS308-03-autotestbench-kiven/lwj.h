char bit_trans[8]={ 1,2,4,8,16,32,64,128 };    //位元轉換對照表
char bit_transo[8]={ 128,64,32,16,8,4,2,1 };    //位元轉換對照表
char htoc_trans[16]={'0','1','2','3','4','5','6','7',
                     '8','9','A','B','C','D','E','F'};

int ctoh(char ch);

char *htostr(unsigned char *chs,int cnt);

int ctoh(char ch)
{
  if(ch>0x39)
    return(ch-0x37);
  else
    return(ch-0x30);
}


char *htostr(unsigned char *chs,int cnt)
{
  char cbuf[600];
  int i;
  for(i=0;i<cnt;i++)
  {
    cbuf[i*2]=htoc_trans[chs[i]>>4];
    cbuf[i*2+1]=htoc_trans[chs[i]&0x0f];
  }
  cbuf[i*2]='\0';
  return cbuf;
}


union TEMP
   {
     unsigned char a[2];
     unsigned int i;
   };
union STEMP
   {
     unsigned char a[2];
     int i;
   };

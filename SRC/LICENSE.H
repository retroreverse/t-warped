/* LICENSE.H: the activation check, part of NTHTWARP.C.  Do not publish or commit. */
void
check_activation(void)             /* compare the code with the BBS's serial */
{
     char here[4],before[4];
     int index,factor;
     char digits[66];
     char expected[46];

     strcpy(digits,serial);
     for (i = 0 ; i < 20 ; i++) {
          serial[i]=0;
          expected[i]=0;
     }
     serial[0]=11;
     serial[1]=digits[0];
     serial[2]=digits[1];
     serial[3]=digits[2];
     serial[4]=digits[3];
     serial[5]=digits[5];
     serial[6]=digits[4];
     serial[7]=digits[6];
     serial[8]=digits[7];
     serial[9]=digits[0];
     serial[10]=digits[2];
     serial[11]=digits[5];
     strcpy(digits,"AR112QGA5D4JU8U7I869P0PEL0MDKS3KGLFX");
     for (i = 1 ; i < 12 ; i++) {
          here[0]=serial[i];
          here[1]=0;
          before[0]=serial[i-1];
          before[1]=0;
          index=here[0];
          factor=before[0];
          index=factor*index*6;
          if (index > 34) {
               while (index > 34) {
                    index=index-35;
               }
          }
          expected[i-1]=digits[index];
     }
     wrong_code=strcmp(expected,activation);
     strcpy(serial,expected);
}

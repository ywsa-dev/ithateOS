extern char* arr1;
extern int j;
void reboot() {
    __asm__ volatile("outb %%al, $0x64" : : "a"(0xFE));
}
void clearscreen(unsigned char a){
    int i=0;
    while(i<80*25*2){
        arr1[i]=0;
        arr1[i+1]=a;
        i+=2;
    }
    j=0;
}
void kSleep(unsigned int ms) {
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x36), "Nd"((unsigned short)0x43));
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)(1193 & 0xFF)), "Nd"((unsigned short)0x40));
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)(1193 >> 8)), "Nd"((unsigned short)0x40));
    for (unsigned int i = 0; i < ms; i++) {
        unsigned short p = 0xFFFF, c;
        unsigned char l, h;
        do {
            __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x00), "Nd"((unsigned short)0x43));
            __asm__ volatile ("inb %1, %0" : "=a"(l) : "Nd"((unsigned short)0x40));
            __asm__ volatile ("inb %1, %0" : "=a"(h) : "Nd"((unsigned short)0x40));
            c = (unsigned short)((h << 8) | l);
        } while (c <= p && (p = c, 1));
    }
}
void kstr(char* str,unsigned char a){
    int i=0;
    while(str[i]){
        if (str[i]=='\n') {
            j=(j/160)*160+160;
            i++;
            continue;
        }
        arr1[j]=str[i];
        arr1[j+1]=a;
        i++;
        j+=2;
    }
}
void kstrm(char* str,unsigned char a,int t){
    int i=0;
    while(str[i]){
        if (str[i]=='\n') {
            j=(j/160)*160+160;
            i++;
            continue;
        }
        arr1[j]=str[i];
        arr1[j+1]=a;
        i++;
        j+=2;
        kSleep(t);
    }
}
void kchar(char ch, unsigned char a) {
    arr1[j] = ch;
    arr1[j + 1] = a;
    j += 2;
}
void knum(int num, unsigned char color) {
    if(!num){
        kchar('0',color);
        return;
    }
    int buf[20];
    int i=0;
    while(num){
        int temp=num%10;
        buf[i]=temp+48;
        num-=temp;
        num/=10;
        i++;
    }
    for(int j=i-1; j>=0; j--){
        kchar((char)(buf[j]),color);
    }
}
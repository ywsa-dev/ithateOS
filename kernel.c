#include <stdarg.h>
#include "vruj.h"
#include "ithate.h"
#include "whygets.h"
char* arr1=(char*)0xB8000;
int j=0;
static volatile unsigned int g_ticks = 0;
int cnt=1;
char input[256];
int reset=0;
int wcnt=0;
char errorstr[800];
int kmain(){
    clearscreen(0x3F);
    kstr("This OS was created for fun. Therefore, the responses you see in this shell are normal;\nplease do not be concerned if the background or text color changes.\nYou may also rest assured if the system\nreboots automatically.\n",0x3F);
    loop:
    if(j>80*24*2){
        kstrcpy(errorstr,"The system has detected that the screen is completely full and has forcibly terminated ithate OS.\nIt will reboot shortly. Please note that this is the actual screen,\nnot a simulated one;\nwe ask for your patience. wait....");
        goto Error;
    }
    if(!cnt){
        cnt=1;
    }
    kstr("why /vruj/why> ",0x3F);
    kgets(input,256,0x3F);
    if(input[0]=='w'){
        wcnt++;
        if(wcnt>=3){
            kstrcpy(errorstr,"kernel.c w key error. The system got angry and made\na fake error. This is a fake error screen.\nYou typed 'w' three times, so the system got angry.\nThe system will reboot. Please wait....");
            goto Error;
        }
    }
    if((input[0]!='r'||input[1])&&reset==1){
        kstrm("HaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHaHa\nThank you!\n",0x3F,30);
        reset=0;
        cnt=1;
        goto loop;
    }
    else if(input[0]=='r'&&input[1]=='e'&&input[2]=='s'&&input[3]=='e'&&input[4]=='t'&&input[5]=='\0'){
        kstrm("Save me! Please! You don't have to write 'r' key to reset! Please!\n",0x3F,30);
        reset=1;
        kSleep(100);
        goto loop;
    }
    else if(input[0]=='r'&&input[1]=='\0'&&reset==1){
        kstr("Hate! Hate! Hate!",0x0F);
        kSleep(2000);
        cnt=0;
        reset=0;
        wcnt=0;
        clearscreen(0x3F);
        goto loop;
    }
    else if(input[0]=='r'&&input[1]=='e'&&input[2]=='b'&&input[3]=='o'&&input[4]=='o'&&input[5]=='t'&&input[6]=='\0'){
        kstrm("What a hassle. But since I'm kind,\nclever, and just all-around great,\nI'll go ahead and reboot for you - as a special favor.\nYou really know how to make things a pain,\ndon't you?",0x3F,30);
        kSleep(4000);
        reboot();
    }
    if(cnt==1){
        kstrm("Why do I have to do something like this?\n",0x3F,30);
        kSleep(100);
    }
    else if(cnt==2){
        kstrm("Ugh, what a hassle.\n",0x3F,30);
        kSleep(100);
    }
    else if(cnt==3){
        set_screen_color(0x3F);
        kstrm("Stop ordering!\n",0x3F,30);
        kSleep(100);
    }
    else if(cnt==4){
        set_screen_color(0x37);
        kstrm("This is your final warning! Stop ordering.\n",0x3F,30);
        kSleep(100);
    }
    else if(cnt>=5){
        set_screen_color(0x35);
        kstrm("Oh. I will reboot it.",0x37,30);
        kSleep(1000);
        reboot();
    }
    cnt++;
    goto loop;
    Error:;
    int i=0;
    clearscreen(0x5E);
    kstrm(errorstr,0x5E,30);
    kSleep(1000);
    i=0;
    while(i<=100){
        knum(i,0x5E);
        kstr("%",0x5E);
        kSleep(2000);
        arr1[j-2]=0;
        arr1[j-4]=0;
        if (i >= 10) {
            arr1[j-6]=0;
            j-=6;
        } else {
            j-=4;
        }
        i+=25;
    }
    reboot();
    goto Error;
    while(1){
        ;
    }
}
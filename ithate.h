void kstrcpy(char *str,const char *str2) {
    int i=0;
    while(str2[i]!='\0'){
        str[i]=str2[i];
        i++;
    }
    str[i]='\0';
}
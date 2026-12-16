void kgets(char* buf, int max_len, unsigned char color) {
    static const char kbd[128] = {
        0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
        '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
        0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
        0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
        '*', 0, ' ', 0
    };
    int i = 0;
    unsigned char status, sc;

    while (1) {
        __asm__ __volatile__ ("inb $0x64, %0" : "=a"(status));
        if (status & 1) {
            __asm__ __volatile__ ("inb $0x60, %0" : "=a"(sc));
            if (!(sc & 0x80) && sc < 128 && kbd[sc]) {
                char c = kbd[sc];
                if (c == '\n') {
                    buf[i] = '\0';
                    j = ((j / 160) + 1) * 160;
                    return;
                } else if (c == '\b' && i > 0) {
                    i--;
                    j -= 2;
                    arr1[j] = ' ';
                    arr1[j + 1] = color;
                } else if (c != '\b' && i < max_len - 1) {
                    buf[i++] = c;
                    arr1[j] = c;
                    arr1[j + 1] = color;
                    j += 2;
                }
            }
        }
    }
}
void set_screen_color(unsigned char color) {
    for (int pos = 1; pos < 80 * 25 * 2; pos += 2) {
        arr1[pos] = color;
    }
}
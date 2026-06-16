#include "keyboard.h"
#include "io.h"

#define KBD_BUF 128

static char buf[KBD_BUF];
static int head;
static int tail;
static int shift;

static const char normal[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',0,
    'a','s','d','f','g','h','j','k','l',';','\'','`',0,'\\',
    'z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',
};

static const char shifted[128] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+', '\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,
    'A','S','D','F','G','H','J','K','L',':','"','~',0,'|',
    'Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',
};

static void push(char c) {
    int next = (tail + 1) % KBD_BUF;
    if (next != head) {
        buf[tail] = c;
        tail = next;
    }
}

void keyboard_init(void) {
    if ((inb(0x64) & 1) == 0) return;
    u8 sc = inb(0x60);
    if (sc == 0x2a || sc == 0x36) { shift = 1; return; }
    if (sc == 0xaa || sc == 0xb6) { shift = 0; return; }
    if (sc & 0x80) return;
    char c = shift ? shifted[sc] : normal[sc];
    if (c) push(c);
}

int keyboard_getchar(void) {
    if (head == tail) return -1;
    char c = buf[head];
    head = (head + 1) % KBD_BUF;
    return c;
}

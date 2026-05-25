#include <reg52.h>
#define uchar unsigned char
#define uint unsigned int
sbit BUZZER = P1^5;
sbit KEY_K1 = P3^3;
sbit w3 = P2^0;
sbit w2 = P2^1;
sbit w1 = P2^2;
sbit w0 = P2^3;
uchar code seg[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
int count_val = 123;
bit is_running = 0;
uchar k = 0;
void delay(uint z) {
    uint x, y;
    for(x = z; x > 0; x--)
        for(y = 110; y > 0; y--);
}
void display() {
    uchar bai,shi,ge;
    bai = count_val/100;
    shi = (count_val%100) / 10;
    ge = count_val%10;
    w3 = 0;
    P0 = seg[ge];
    delay(1);
    P0 = 0xff;
    w3 = 1;
    w2 = 0;
    P0 = seg[shi];
    delay(1);
    P0 = 0xff;
    w2 = 1;
    w1 = 0;
    P0 = seg[bai];
    delay(1);
    P0 = 0xff;
    w1 = 1;
    w0 = 0;
    P0 = 0x00; 
    delay(1);
    P0 = 0xff;
    w0 = 1;
}
void Timer_Init() {
    TMOD = 0x61;
    TH0 = (65536 - 50000)/256;
    TL0 = (65536 - 50000)%256;
    TH1 = 0xFF;
    TL1 = 0xFF;
    EA = 1;
    ET0 = 1;
    ET1 = 1;
    TR1 = 1;
    TR0 = 0;
}
void main() {
    Timer_Init();
    BUZZER = 1;
    while(1) {
        display();			 
        if (KEY_K1==0&&!is_running&&count_val==123){
            delay(10);
            if (KEY_K1 == 0) {
                while(!KEY_K1) {
                    display();
                }
                is_running=1;
                TR0 = 1;	
            }
        }
        if (count_val == 0) {
            BUZZER = 0;
            TR0 = 0;
            is_running = 0;
        }
    }
}
void T0_init() interrupt 1 {
    TH0 = (65536 - 50000) / 256;
    TL0 = (65536 - 50000) % 256;
    if (is_running) {
        k++;
        if (k >= 2) {
            k = 0;
            if (count_val > 0) {
                count_val--;
            }
        }
    }
}
void T1_init() interrupt 3 {
    if (count_val > 0 && count_val < 123) {
        if (is_running) {
            is_running = 0;
            TR0 = 0;
        } else {
            is_running = 1;
            TR0 = 1;
        }
    }
}
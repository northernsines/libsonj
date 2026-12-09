#import "win.h"
#import <unistd.h>

int main(void) {
    Win* win = winCreate(2000, 1000);
    while(1) sleep(1);
}
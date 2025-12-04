#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>



int rightmost_one(unsigned x){
    for(int i = 1; i < 32; i++){

        if(((x >> i) & 1)) {
            return 1U << i;
        }
    }
    return -1;

}
int main () {
    
    int hex = 0x66C0;
    printf("%X\n", hex);
    printf("%04X\n", rightmost_one(hex));
    

   return 0;
}




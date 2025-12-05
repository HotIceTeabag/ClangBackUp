#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define table_size 524288
#define str_size 12


//문자열 구조체
typedef struct myString{
    char name[str_size];
    int len;
}mystring;

//문자열의 리스트 구조체
typedef struct stringChain{
    mystring* ptr;
    int freq;
    struct stringChain* next;
}stringchain;//이거 필요 없을지도?

typedef mystring* strptr;
typedef stringchain* strlist;





int main(){


    
    return 0;
}
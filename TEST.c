#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct list{
    int n;
    struct list* next;
}list;

void insert(list** temp, int num){
    list* newNode = calloc(1, sizeof(list));
    newNode->n = num;

    newNode->next = *temp;
    *temp = newNode;
    return;
}

//초기사용엔 moved에 0 넣기
void hanoi(list* top1, list* top2, list* top3, int movbefore){
    if((top3->n == 1) && (top1 == NULL && top2 == NULL)){

        return;
    }

    *moves++;
    int thismov;
    if(movbefore != 1){

        thismov = 1;

    }else{

        

    }

    hanoi(top1, top2, top3, thismov, moves, rep);
    return;
}


int main(){
    int blocks, rep, moveTopOne = 0;
    list *top1 = NULL, *top2 = NULL, *top3 = NULL;

    scanf("%d", &blocks);

    for(int i = blocks; i >= 1; i--){
        insert(&top1, i);
    }

    rep = pow(2, blocks) - 1;

    hanoi(top1, top2, top3, 0, 0, rep);




    return 0;
}
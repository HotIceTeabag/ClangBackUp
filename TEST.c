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

list* pop(list** source){
    if(*source == NULL)return NULL;
    list* temp = *source;
    *source = (*source)->next;

    temp->next = NULL;

    return temp;
}

void moveBlock(list** from, list** to){
    list* temp = pop(from);
    if(temp == NULL)return;

    temp->next = *to;
    *to = temp;
    return;
}

//초기사용엔 moved에 0 넣기
void hanoi(int blocks, list** source, list** temp, list** target){
    if(blocks == 1){
        moveBlock(source, target);
        return;
    }
    hanoi(blocks - 1, source, target, temp);

    moveBlock(source, target);

    hanoi(blocks - 1, temp, source, target);
    return;
}

void printList(list* head) {
    if (head == NULL) {
        printf("(비어있음)");
    } else {
        list* cur = head;
        while (cur != NULL) {
            printf("[%d] ", cur->n); // [원판번호] 형식으로 출력
            cur = cur->next;
        }
    }
    printf("\n");
}

// 3개의 기둥 상태를 모두 보여주는 함수
void printTop(list* t1, list* t2, list* t3) {
    printf("\n=== 현재 타워 상태 ===\n");
    printf("A 기둥: "); printList(t1);
    printf("B 기둥: "); printList(t2);
    printf("C 기둥: "); printList(t3);
    printf("======================\n\n");
}


int main(){
    int blocks, rep, moveTopOne = 0;
    list *top1 = NULL, *top2 = NULL, *top3 = NULL;

    scanf("%d", &blocks);

    for(int i = blocks; i >= 1; i--){
        insert(&top1, i);
    }

    rep = pow(2, blocks) - 1;

    printf("--- [초기 상태] ---\n");
    printTop(top1, top2, top3); // <--- 여기서 출력!

    hanoi(blocks, &top1, &top2, &top3);

    printf("--- [이동 완료] ---\n");
    printTop(top1, top2, top3); // <--- 결과 확인!

    return 0;
}
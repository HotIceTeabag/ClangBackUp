#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

/*
맵 파일은 노드의 경우 NODE A:B:C:D(각각 ABCD가 독립적인 노드)
간선의 경우 EDGE {A:B}{A:C}{C:D}와 같이 구현
NODE로 시작하는 줄이 하나만 있을 수도, 더 많을수도 있고, 간선도 마찬가지
따라서 첫 네글자를 분석해 명령어의 종류를 확정시키고, 그 이후 while연산을 통해 문자열 끝까지 파싱하며 명령어를 이행함
*/

#define HashSize 256

void mapLoding(int stat);


typedef struct GEdges edges;

typedef struct contaner{
    int it;
    char* ptr;
    int len;
}cont;

typedef struct GNode{
    struct GNode* next;
    char name[52];
    edges* edg;
    int eCount;
} gnode;

struct GEdges{
    struct GEdges* next;
    gnode* node;
};

typedef gnode* GRAPH;

typedef struct GHashT{
    char name[52];
    gnode* node;
    struct GHashT* next;
}ghash;

void removeSpace(char** chr, int dir, char* origin){
    if(**chr == '\0')return;

    if(dir == 1){
        while(**chr == ' ')(*chr)++;
    }else{
        while(**chr == ' '){
            (*chr)--;
            if(*chr == origin)break;
        }
    }
    return;
}

ghash** makeHashTable(int size){
    ghash** newHashTable = (ghash**)malloc(sizeof(ghash*)*size);

    for(int i = 0; i < size; i++){
        newHashTable[i] = NULL;
    }

    return newHashTable;
}

int toHash(char* name, ghash** hashTable){
    int a = 0;
    while(*name != '\0' && *name != '\n'){
        a = (a*31 + *name) & (HashSize-1);
        name++;
    }

    return a&(HashSize-1);
}

void addGnode(GRAPH* grph, char* initial, ghash** hashTable){
    int hashNum = -1;

    gnode* newNode = (gnode*)malloc(sizeof(gnode));
    if (newNode == NULL){
        return;
    }
    
    strcpy(newNode->name, initial);
    newNode->next = NULL;
    newNode->edg = NULL;
    newNode->eCount = 0;
    if(*grph == NULL)*grph = newNode;
    else{
        gnode* fixer = *grph;
        while(fixer->next != NULL){
            fixer = fixer->next;
        }
        fixer->next = newNode;
    }

    ghash* newHash = (ghash*)malloc(sizeof(ghash));
    hashNum = toHash(newNode->name, hashTable);
    strcpy(newHash->name, newNode->name);
    newHash->node = newNode;
    newHash->next = NULL;

    if(hashTable[hashNum] == NULL)hashTable[hashNum] = newHash;
    else{
        ghash* fixer = hashTable[hashNum];
        while(fixer->next){
            fixer = fixer->next;
        }
        fixer->next = newHash;
    }
}


void addGedge(gnode* nodeA, gnode* nodeB){
    if(nodeA==nodeB)return;

    edges* fixerA = nodeA->edg;
    while(fixerA != NULL){
        if(fixerA->node == nodeB)return;
        fixerA = fixerA->next;
    }

    edges* fixerB = nodeB->edg;
    while(fixerB != NULL){
        if(fixerB->node == nodeA)return;
        fixerB = fixerB->next;
    }

    edges* a = (edges*)malloc(sizeof(edges));
    a->next = nodeA->edg;
    a->node = nodeB;

    nodeA->edg = a;
    nodeA->eCount++;

    edges* b = (edges*)malloc(sizeof(edges));
    b->next = nodeB->edg;
    b->node = nodeA;

    nodeB->edg = b;
    nodeB->eCount++;
}

cont firstPassing(char* str){
    cont a;
    a.it=0;
    a.ptr=str;
    a.len=0;
    char cmp[5];
    memset(cmp, 0, sizeof(cmp));

    for(int i = 0; i < 5 && str[i] != '\0'; i++, a.ptr++){
        cmp[i] = str[i];
    }
    cmp[4] = '\0';

    if(strcmp(cmp, "NODE") == 0){
        a.it = 1;
    }else if(strcmp(cmp, "EDGE") == 0){
        a.it = 2;
    }else{
        a.it = 3;
    }

    while( *(a.ptr) == '\0' || *(a.ptr) == ' ' || *(a.ptr) == ':')a.ptr++;

    return a;
}

char* passingNode(cont* contaner){
    if(*contaner->ptr == '\0' || *contaner->ptr == '\n')return NULL;

    char* helper, *fixer;
    helper = fixer = contaner->ptr;
    while(*fixer != ':' && *fixer != '\n' && *fixer != '\0')fixer++;
    contaner->ptr = fixer;

    while(fixer != helper && *(fixer-1) == ' ')fixer--;
    while(helper != fixer && *helper == ' ')helper++;

    if(fixer==helper){
        printf("\n잘못된 노드 입력 감지!\n이후의 노드 입력이 무시됩니다.\n\n");
        return NULL;
    }

    int len = fixer - helper;
    char* str = (char*)malloc((len+1)*sizeof(char));
    
    for(int i = 0; i < len; i++)str[i] = *helper++;
    str[len] = '\0';

    if(*contaner->ptr == ':')contaner->ptr++;

    return str;
}

char* passingEdge(cont* contaner){
    //개발해야함, 작은 함수들을 사용해서 만들어봐야
    
}

/*맵 읽어서 그래프에 적용, 해시테이블 입력*/
void readMAP(GRAPH* MAP, ghash** hashMap){
    FILE* reader;
    reader = fopen("assets/SavedMap.txt", "r");

    char str[200];
    int seq = 0, detec;

    while (fgets(str, 200, reader) != NULL) {

        cont fixer = firstPassing(str);
        switch(fixer.it){
            case 1: //노드 추가
                detec = 1;
                mapLoding(1);
                while(detec){
                    char* nodeName = passingNode(&fixer);
                    if(nodeName){
                        addGnode(MAP,nodeName,hashMap);
                        detec = 1;
                        free(nodeName);
                    }else detec = 0;
                }
                break;
            case 2: //간선 연결
                mapLoding(2);
                
                break;
            
            case 3:

                break;

            default:
                break;
        }
    }
    
    fclose(reader);
}

void printHashTable(ghash** hashTable, int size){
    ghash* fixer;

    printf("HashTable serching...\n");

    for(int i = 0; i < size; i++){
        fixer = hashTable[i];
        while(fixer){
            printf("NodeName: \"%s\" HashTableNum: %d\n", fixer->name, i);
            fixer = fixer->next;
        }
    }
    printf("\n");
}

void printGraph(GRAPH MAP){
    if(!MAP){
        printf("This GRAPH is EMPTY!!!\n");
        return;
    }

    printf("Map searching...\n");
    
    gnode* fixer = MAP;
    while(fixer){
        printf("NodeName: %s\n", fixer->name);
        fixer = fixer->next;
    }
    printf("\n");
}


int main(){
    GRAPH MAP = NULL;
    printGraph(MAP);

    ghash** hashTable = makeHashTable(HashSize);  //빈 해시테이블 만들기
    readMAP(&MAP, hashTable);                      //여기에서 맵을 읽어서 해시테이블 구성, 그래프 입력 해야함

    printHashTable(hashTable, HashSize);
    printGraph(MAP);

    printf("END");
    return 0;
}

void mapLoding(int stat){

    switch(stat){
        case 1:
        printf("Loding Nodes...\n");
        return;

        case 2:
        printf("Loding Edges...\n");
        return;

        case 3:
        printf("\n");
        return;

        case 4:
        printf("\n");
        return;

        default:
        printf("ERROR!\n");
        return;
    };

    return;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SYMBOLS 256

struct Node{
    int ch;
    int count;
    double p;
    double Q;
    int length;
    char code[64];
};

unsigned char* readFile(const char* path,long* size){
    FILE* f=fopen(path,"rb");
    if (f==NULL) return NULL;
    fseek(f,0,SEEK_END);
    long n=ftell(f);
    rewind(f);
    unsigned char* buf=(unsigned char*)malloc(n+1);
    if (fread(buf,1,n,f)!=(size_t)n){
        fclose(f);
        free(buf);
        return NULL;
    }
    buf[n]=0;
    fclose(f);
    *size=n;
    return buf;
}

int decodeUTF8(const unsigned char* b,long size,int* out){
    int cnt=0;
    long i=0;
    while (i<size){
        int c=b[i];
        int cp=c;
        int adv=1;
        if ((c&0xE0)==0xC0 && i+1<size){
            cp=((c&0x1F)<<6)|(b[i+1]&0x3F);
            adv=2;
        } else if ((c&0xF0)==0xE0 && i+2<size){
            cp=((c&0x0F)<<12)|((b[i+1]&0x3F)<<6)|(b[i+2]&0x3F);
            adv=3;
        } else if ((c&0xF8)==0xF0 && i+3<size){
            cp=((c&0x07)<<18)|((b[i+1]&0x3F)<<12)|((b[i+2]&0x3F)<<6)|(b[i+3]&0x3F);
            adv=4;
        }
        out[cnt++]=cp;
        i+=adv;
    }
    return cnt;
}

void encodeUTF8(int cp,char* out){
    if (cp<0x80){
        out[0]=cp;
        out[1]=0;
    } else if (cp<0x800){
        out[0]=0xC0|(cp>>6);
        out[1]=0x80|(cp&0x3F);
        out[2]=0;
    } else if (cp<0x10000){
        out[0]=0xE0|(cp>>12);
        out[1]=0x80|((cp>>6)&0x3F);
        out[2]=0x80|(cp&0x3F);
        out[3]=0;
    } else {
        out[0]=0xF0|(cp>>18);
        out[1]=0x80|((cp>>12)&0x3F);
        out[2]=0x80|((cp>>6)&0x3F);
        out[3]=0x80|(cp&0x3F);
        out[4]=0;
    }
}

int utf8Bytes(int cp){
    if (cp<0x80) return 1;
    if (cp<0x800) return 2;
    if (cp<0x10000) return 3;
    return 4;
}

int utf8Len(const char* s){
    int n=0;
    while (*s){
        if (((unsigned char)*s&0xC0)!=0x80) n++;
        s++;
    }
    return n;
}

void symbolName(int cp,char* buf){
    if (cp==' '){
        strcpy(buf,"_");
    } else if (cp=='\n'){
        strcpy(buf,"\\n");
    } else if (cp=='\r'){
        strcpy(buf,"\\r");
    } else if (cp=='\t'){
        strcpy(buf,"\\t");
    } else if (cp<32){
        sprintf(buf,"U+%04X",cp);
    } else {
        encodeUTF8(cp,buf);
    }
}

int countSymbols(int* cps,int total,struct Node* items){
    int n=0;
    for (int i=0;i<total;i++){
        int found=-1;
        for (int j=0;j<n;j++){
            if (items[j].ch==cps[i]){
                found=j;
                break;
            }
        }
        if (found>=0){
            items[found].count++;
        } else if (n<MAX_SYMBOLS){
            items[n].ch=cps[i];
            items[n].count=1;
            items[n].Q=0;
            items[n].length=0;
            items[n].code[0]=0;
            n++;
        }
    }
    for (int i=0;i<n;i++){
        items[i].p=(double)items[i].count/total;
    }
    return n;
}

int loadSymbols(int argc,char* argv[],struct Node items[],int** cpsOut,int* totalOut){
    const char* filename="Naruto.txt";
    if (argc>1){
        filename=argv[1];
    }
    long size=0;
    unsigned char* bytes=readFile(filename,&size);
    if (bytes==NULL){
        printf("\nфайл %s не найден\n",filename);
        return -1;
    }
    int* cps=(int*)malloc(sizeof(int)*(size+1));
    int total=decodeUTF8(bytes,size,cps);
    free(bytes);
    if (total==0){
        printf("\nфайл пустой\n");
        return -1;
    }
    int n=countSymbols(cps,total,items);
    printf("\nразмер файла: %ld байт\n",size);
    printf("символов в файле: %d, различных: %d\n",total,n);
    *cpsOut=cps;
    *totalOut=total;
    return n;
}

void sortByProb(struct Node arr[],int n){
    for (int i=0;i<n-1;i++){
        for (int j=0;j<n-i-1;j++){
            if (arr[j].p<arr[j+1].p){
                struct Node tmp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=tmp;
            }
        }
    }
}

void getBinaryFraction(double value,int length,char* out){
    out[0]='\0';
    for (int i=0;i<length;i++){
        value*=2;
        int bit=(int)value;
        out[i]='0'+bit;
        out[i+1]='\0';
        if (value>=1.0){
            value-=1.0;
        }
    }
}

double entropy(struct Node items[],int n){
    double H=0.0;
    for (int i=0;i<n;i++){
        H-=items[i].p*log2(items[i].p);
    }
    return H;
}

double avgLength(struct Node items[],int n){
    double L=0.0;
    for (int i=0;i<n;i++){
        L+=items[i].p*items[i].length;
    }
    return L;
}

double kraftSum(struct Node items[],int n){
    double K=0.0;
    for (int i=0;i<n;i++){
        K+=pow(2.0,-items[i].length);
    }
    return K;
}

void printLine(int w){
    for (int i=0;i<w;i++){
        putchar('-');
    }
    putchar('\n');
}

void printCodeTable(struct Node items[],int n,const char* title){
    printf("\n%s\n",title);
    printLine(77);
    printf("|  Символ  | Вероятность символа |   Кодовое слово   | Длина кодового слова |\n");
    printLine(77);
    for (int i=0;i<n;i++){
        char name[16];
        symbolName(items[i].ch,name);
        int pad=6-utf8Len(name);
        if (pad<0) pad=0;
        printf("|    %s%*s| %-19.4f | %-18s| %-20d |\n",name,pad,"",items[i].p,items[i].code,items[i].length);
    }
    printLine(77);
}

void printCheckTable(struct Node items[],int n,const char* title){
    double K=kraftSum(items,n);
    double H=entropy(items,n);
    double L=avgLength(items,n);
    printf("\n%s\n",title);
    printLine(109);
    printf("| Неравенство Крафта | Энтропия исходного текста | Средняя длина кодового слова | Избыточность кода         |\n");
    printLine(109);
    printf("| %-18.4f | %-25.4f | %-28.4f | %-25.4f |\n",K,H,L,L-H);
    printLine(109);
    printf("неравенство Крафта %s (сумма 2^(-L) = %.4f <= 1)\n",K<=1.0+1e-9?"выполняется":"НЕ выполняется",K);
}

void encodeFragment(struct Node items[],int n,int* cps,int total){
    int frag=total<100?total:100;
    long bits=0;
    long bytes=0;

    printf("\n--- закодированные первые %d символов ---\n",frag);
    for (int i=0;i<frag;i++){
        int k=-1;
        for (int j=0;j<n;j++){
            if (items[j].ch==cps[i]){
                k=j;
                break;
            }
        }
        printf("%s",items[k].code);
        bits+=items[k].length;
        bytes+=utf8Bytes(cps[i]);
    }
    printf("\n\n");
    printf("длина закодированной последовательности: %ld бит\n",bits);
    printf("исходный размер: %ld бит (%ld байт)\n",bytes*8,bytes);
    printf("коэффициент сжатия: %.2f (%.2f%% от исходного)\n",(double)(bytes*8)/bits,(double)bits/(bytes*8)*100.0);
}

void buildShannonCode(struct Node items[],int n){
    double Q=0.0;
    for (int i=0;i<n;i++){
        items[i].Q=Q;
        Q+=items[i].p;
    }
    for (int i=0;i<n;i++){
        items[i].length=(int)ceil(-log2(items[i].p));
        if (items[i].length<1) items[i].length=1;
        if (items[i].length>63) items[i].length=63;
        getBinaryFraction(items[i].Q,items[i].length,items[i].code);
    }
}

int main(int argc,char* argv[]){
    struct Node items[MAX_SYMBOLS];
    int* cps=NULL;
    int total=0;
    int n=loadSymbols(argc,argv,items,&cps,&total);
    if (n<0) return 1;

    sortByProb(items,n);
    buildShannonCode(items,n);

    printCodeTable(items,n,"Код Шеннона");
    printCheckTable(items,n,"Код Шеннона");
    encodeFragment(items,n,cps,total);

    free(cps);
    return 0;
}
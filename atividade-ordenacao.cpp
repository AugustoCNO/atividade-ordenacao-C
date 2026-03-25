#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int comparacoes, trocas;


void imprimir(int v[], int n){
    int i;
    for(i=0;i<n;i++)
        printf("%d ", v[i]);
    printf("\n");
}

/* bubble */

void bubbleSort(int v[], int n){
    int i,j,temp;
    for(i=0;i<n-1;i++){
        for(j=0;j<n-i-1;j++){
            comparacoes++;
            if(v[j]>v[j+1]){
                temp=v[j];
                v[j]=v[j+1];
                v[j+1]=temp;
                trocas++;
            }
        }
    }
}

/* selection */

void selectionSort(int v[], int n){
    int i,j,min,temp;
    for(i=0;i<n-1;i++){
        min=i;
        for(j=i+1;j<n;j++){
            comparacoes++;
            if(v[j]<v[min])
                min=j;
        }
        if(min!=i){
            temp=v[i];
            v[i]=v[min];
            v[min]=temp;
            trocas++;
        }
    }
}

/* insertion */

void insertionSort(int v[], int n){
    int i,j,chave;
    for(i=1;i<n;i++){
        chave=v[i];
        j=i-1;
        while(j>=0 && v[j]>chave){
            comparacoes++;
            v[j+1]=v[j];
            j--;
            trocas++;
        }
        v[j+1]=chave;
    }
}

/* quick */

int particiona(int v[], int ini, int fim){
    int pivo=v[fim];
    int i=ini-1,j,temp;

    for(j=ini;j<fim;j++){
        comparacoes++;
        if(v[j]<pivo){
            i++;
            temp=v[i]; v[i]=v[j]; v[j]=temp;
            trocas++;
        }
    }

    temp=v[i+1]; v[i+1]=v[fim]; v[fim]=temp;
    trocas++;

    return i+1;
}

void quickSort(int v[], int ini, int fim){
    if(ini<fim){
        int p=particiona(v,ini,fim);
        quickSort(v,ini,p-1);
        quickSort(v,p+1,fim);
    }
}

/* merge */

void merge(int v[], int ini, int meio, int fim){
    int temp[MAX];
    int i=ini,j=meio+1,k=0;

    while(i<=meio && j<=fim){
        comparacoes++;
        if(v[i]<v[j])
            temp[k++]=v[i++];
        else
            temp[k++]=v[j++];
    }

    while(i<=meio) temp[k++]=v[i++];
    while(j<=fim) temp[k++]=v[j++];

    for(i=ini,k=0;i<=fim;i++,k++){
        v[i]=temp[k];
        trocas++;
    }
}

void mergeSort(int v[], int ini, int fim){
    if(ini<fim){
        int meio=(ini+fim)/2;
        mergeSort(v,ini,meio);
        mergeSort(v,meio+1,fim);
        merge(v,ini,meio,fim);
    }
}

/* shell*/

void shellSort(int v[], int n){
    int gap,i,j,temp;
    for(gap=n/2;gap>0;gap/=2){
        for(i=gap;i<n;i++){
            temp=v[i];
            j=i;
            while(j>=gap && v[j-gap]>temp){
                comparacoes++;
                v[j]=v[j-gap];
                j-=gap;
                trocas++;
            }
            v[j]=temp;
        }
    }
}

/*Heap*/

void heapify(int v[], int n, int i){
    int maior=i;
    int esq=2*i+1;
    int dir=2*i+2;
    int temp;

    if(esq<n){
        comparacoes++;
        if(v[esq]>v[maior]) maior=esq;
    }

    if(dir<n){
        comparacoes++;
        if(v[dir]>v[maior]) maior=dir;
    }

    if(maior!=i){
        temp=v[i]; v[i]=v[maior]; v[maior]=temp;
        trocas++;
        heapify(v,n,maior);
    }
}

void heapSort(int v[], int n){
    int i,temp;

    for(i=n/2-1;i>=0;i--)
        heapify(v,n,i);

    for(i=n-1;i>=0;i--){
        temp=v[0]; v[0]=v[i]; v[i]=temp;
        trocas++;
        heapify(v,i,0);
    }
}

int main(){

    int v[MAX];
    int n=0, qtd, valor, op;

    printf("Escolha o algoritmo:\n");
    printf("[1] - Bubble\n [2] - Selection\n [3] - Insertion\n [4] - Quick\n [5] - Merge\n [6] - Shell\n [7] - Heap\n");
    scanf("%d",&op);

    printf("Quantos valores deseja inserir? ");
    scanf("%d",&qtd);

    int i;
    for(i=0;i<qtd;i++){

        printf("Digite o valor: ");
        scanf("%d",&valor);

        v[n++] = valor;

        comparacoes = 0;
        trocas = 0;

        switch(op){
            case 1: bubbleSort(v,n); break;
            case 2: selectionSort(v,n); break;
            case 3: insertionSort(v,n); break;
            case 4: quickSort(v,0,n-1); break;
            case 5: mergeSort(v,0,n-1); break;
            case 6: shellSort(v,n); break;
            case 7: heapSort(v,n); break;
        }

        printf("Estrutura atual: ");
        imprimir(v,n);

        printf("Comparacoes: %d | Trocas: %d\n\n", comparacoes, trocas);
    }

    return 0;
}

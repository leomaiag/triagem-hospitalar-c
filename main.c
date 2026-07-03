#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Paciente{
    char cor[30]; 
    char preferencial[30];
    int tempo;
};

int valorCor(char *cor){
    if (strcmp(cor, "Vermelho") == 0) return 1;
    if (strcmp(cor, "Laranja") == 0) return 2;
    if (strcmp(cor, "Amarelo") == 0) return 3;
    if (strcmp(cor, "Verde") == 0) return 4;
    if (strcmp(cor, "Azul") == 0) return 5;
    return 6;
}

int compara(const void *a, const void *b){
    struct Paciente *p1 = (struct Paciente *)a;
    struct Paciente *p2 = (struct Paciente *)b;

    int compara1 = valorCor(p1->cor);
    int compara2 = valorCor(p2->cor);

    if (compara1 != compara2) {
        return compara1 - compara2;
    }

    if (compara1 == 1 || compara1 == 2){
        return p2->tempo - p1->tempo;
    } 
    else{
        int pref1 = (strcmp(p1->preferencial, "N/A") != 0); 
        int pref2 = (strcmp(p2->preferencial, "N/A") != 0);

        if (pref1 == 1 && pref2 == 0) return -1;
        if (pref1 == 0 && pref2 == 1) return 1;

        return p2->tempo - p1->tempo;
    }
}

int main(int argc, char *argv[]){
    if (argc < 2) {
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL){
        return 1;
    }

    int capacidade = 10;
    struct Paciente *lista = malloc(capacidade * sizeof(struct Paciente));
    int n = 0;
    
    if (lista == NULL){
        fclose(f);
        return 1;
    }

    char linha[200];

    while (fgets(linha, 200, f) != NULL){
        
        if (n >= capacidade){
            capacidade *= 2; 
            struct Paciente *listaMaior = realloc(lista, capacidade * sizeof(struct Paciente));
            if (listaMaior == NULL){
                free(lista);
                fclose(f);
                return 1;
            }
            lista = listaMaior;
        }

        linha[strcspn(linha, "\n")] = 0;

        if (sscanf(linha, "%[^,], %[^,], %d", lista[n].cor, lista[n].preferencial, &lista[n].tempo) == 3){          
            if (strcmp(lista[n].cor, "Laranja") == 0){
                if (lista[n].tempo > 10) strcpy(lista[n].cor, "Vermelho");
            }
            else if (strcmp(lista[n].cor, "Amarelo") == 0){
                if (lista[n].tempo > 60) strcpy(lista[n].cor, "Laranja");
            }
            else if (strcmp(lista[n].cor, "Verde") == 0){
                if (lista[n].tempo > 120) strcpy(lista[n].cor, "Amarelo");
            }
            else if (strcmp(lista[n].cor, "Azul") == 0){
                if (lista[n].tempo > 240) strcpy(lista[n].cor, "Verde");
            }   
            n++;
        }
    }
    fclose(f);

    qsort(lista, n, sizeof(struct Paciente), compara);


    FILE *saida = fopen("OrdemDeAtendimentos.csv", "w");
    if (saida == NULL){
        free(lista); 
        return 1;
    }

    int i;
    for (i = 0; i < n; i++){
        fprintf(saida, "%s, %s, %d\n", lista[i].cor, lista[i].preferencial, lista[i].tempo);
    }
    fclose(saida);

    free(lista);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

typedef struct Doc {
    int id;
    int paginas;
    struct Doc *prox;
} Documento;

typedef struct {
    Documento *entrada; // Ponteiro auxiliar A
    Documento *saida;   // Ponteiro auxiliar B
} Spooler;

void inicializar(Spooler *s) {
    s->entrada = NULL;
    s->saida = NULL;
}

void mostrarStatus(Spooler *s) {
    Documento *aux = s->saida;
    printf("\n--- STATUS DO SPOOLER ---\n");
    if (aux == NULL) {
        printf("Nenhum documento aguardando.\n");
    } else {
        while (aux != NULL) {
            printf("[ID: %d | Pgs: %d] -> ", aux->id, aux->paginas);
            aux = aux->prox;
        }
        printf("NULL\n");
    }
    printf("-------------------------\n");
}

// --- SUA TAREFA: Identifique a lógica e implemente ---

// 1. Armazena um novo documento na estrutura
void receberDocumento(Spooler *s, int id, int paginas) {
    Documento *novo = (Documento*)malloc(sizeof(Documento));
    //verificar se malloc funcionou
    if(novo == NULL) return;
    
    novo -> id = id;
    novo -> paginas = paginas;
    novo -> prox = NULL;    

    if (s -> saida == NULL){
        s -> saida = novo;
        s -> entrada = novo;        
    }else {
        s -> entrada -> prox = novo;
        s -> entrada = novo;       
    }    
}

// 2. Retira o documento correto para impressão e limpa memória
int processarImpressao(Spooler *s) {
    // TODO: Lógica de remoção baseada na regra de negócio e free()
    if (s -> saida == NULL){ //lista vazia
        return -1;
    }
    
    Documento *removido = s -> saida;
    int idRemovido = removido -> id;
    s -> saida = removido -> prox;
    if(s -> saida == NULL){
        s -> entrada == NULL;
    }
    free(removido);
    return idRemovido; 
}

// --- FIM DA SUA TAREFA ---

int main() {
    Spooler impressora;
    inicializar(&impressora);
    
    int opcao, id, pags, idImpresso;

    do {
        printf("\nSISTEMA DE IMPRESSAO:\n");
        printf("1 - Enviar Documento\n");
        printf("2 - Imprimir Proximo\n");
        printf("3 - Ver Status\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("ID do doc: ");
                scanf("%d", &id);
                printf("Paginas: ");
                scanf("%d", &pags);
                receberDocumento(&impressora, id, pags);
                break;
            case 2:
                idImpresso = processarImpressao(&impressora);
                if (idImpresso != -1) printf("\n>>> IMPRIMINDO ID: %d <<<\n", idImpresso);
                else printf("\n>>> Nada para imprimir! <<<\n");
                break;
            case 3:
                mostrarStatus(&impressora);
                
                break;
            case 0: break;
            default: printf("Invalido!\n");
        }
    } while (opcao != 0);

    return 0;
}
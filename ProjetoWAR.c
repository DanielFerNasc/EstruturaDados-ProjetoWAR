#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Definições das Constantes
#define TAM_STRING 50


// Definição da Estrutura
typedef struct {
    char nome[TAM_STRING];
    char cor[TAM_STRING];
    int tropas;
} Territorio;


// Função para Limpar o Buffer do Teclado
void limparBufferEntrada(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);    
}


//Liberando a Memoria
void LiberaMem(Territorio *ptr){
    free(ptr);
    printf("Memoria Liberada!");
}


// Função para Cadastro dos Territórios
void Cadastro(Territorio *ptr1, int aux1){
    // Lendo os valores do jogador
    for (int i = 0; i < aux1; i++){
        printf("\nTerritório %d\n", i+1);
        printf("Nome do Territorio: ");
        fgets(ptr1[i].nome, 30, stdin);

        printf("Cor da Tropa: ");
        fgets(ptr1[i].cor, 10, stdin);
        
        ptr1[i].nome[strcspn(ptr1[i].nome, "\n")] = '\0';
        ptr1[i].cor[strcspn(ptr1[i].cor, "\n")] = '\0';

       printf("Quantidade da Tropa: ");
       scanf("%d", &ptr1[i].tropas);
       limparBufferEntrada(); //Limpa o '\n' deixado pelo scanf()
    }
    printf("\nCadastro Finalizado!\n");
}


// Função para Exibir o Mapa de Territórios
void Mapa(Territorio *ptr3, int aux3){
    printf("=====================================\n");
    printf("     MAPA DO MUNDO - ESTADO ATUAL    \n");
    printf("=====================================\n");
   
    // Apresentando os territórios cadastrados
    for (int i = 0; i < aux3; i++){
        printf("\n%d. %s => Execito= %s | Tropas= %d", i+1, ptr3[i].nome, ptr3[i].cor, ptr3[i].tropas);
    }
}


// Função Batalha
void Atacar(Territorio *ptr2, int aux2){
        int A, D;
        printf("Territorio Atacante [1 até %d]: ", aux2);
        scanf("%d", &A);
        limparBufferEntrada();
        printf("Territorio Defensor [1 até %d]: ", aux2);
        scanf("%d", &D);
        limparBufferEntrada();
        // Inicializa a semente do gerador com base no tempo atual
        int d_A, d_D;
        srand(time(NULL));
        d_A = (rand() % 6) + 1;  // entre 1 e 6
        printf("Atacante %s obteve: %d \n", ptr2[A-1].nome, d_A);
        
        d_D = (rand() % 6) + 1;  // entre 1 e 6
        printf("Defensor %s obteve: %d \n", ptr2[D-1].nome, d_D);

        if(d_A > d_D){
            printf("Vitoria do Atacante %s\n", ptr2[A-1].nome);
            printf("Defensor %s perdeu 1 Tropa\n", ptr2[D-1].nome);
            if (ptr2[D-1].tropas > 0){
                ptr2[A-1].tropas++;
                ptr2[D-1].tropas--;
            }else{
                printf("Defensor %s\n está sem tropa!\n", ptr2[D-1].nome);
            }
            
        }else if (d_A < d_D){
            printf("Vitoria do Defensor %s\n", ptr2[D-1].nome);
            printf("Atacante %s perdeu 1 Tropa\n", ptr2[A-1].nome);
            if (ptr2[A-1].tropas > 0){
                ptr2[D-1].tropas++;
                ptr2[A-1].tropas--;
            }else{
                printf("Atacante %s\n está sem tropa!\n", ptr2[A-1].nome);
            }

        }else{
            printf("Empate!\n");
        }
}

int main(){
    //Variáveis Declaradas
    int qtd, Atacante, Defensor, Opcao;
    
    printf("=====================================\n");
    printf("                 WAR                  \n");
    printf("=====================================\n");
    printf("---   Quantidade de Territorios   ---\n");
    printf("Digite a Quantidade de Territorio Desejada: ");
    scanf("%d", &qtd);
    limparBufferEntrada(); //Limpa o '\n' deixado pelo scanf()

    //Alocação Dinâmica de Teritório
    Territorio *territory = (Territorio*)calloc(qtd, sizeof(Territorio));

    // Função para Cadastro dos Territórios
    Cadastro(territory, qtd);

    // Função Exibir o Mapa Atual
    printf("\n");
    Mapa(territory, qtd);

    //Iniciando a Batalha
    do{
        //Função Atacar
        printf("\n\n");
        printf("=====================================\n");
        printf("          SELEÇÃO DA BATALHA         \n");
        printf("=====================================\n");
        printf("\n");
        Atacar(territory, qtd);
        printf("\n");
        Mapa(territory, qtd);
        printf("\n\n");
        printf("Pressione '1' para continuar ou '0' para sair: ");
        scanf("%d", &Opcao);
        limparBufferEntrada(); //Limpa o '\n' deixado pelo scanf()
    }while (Opcao != 0);
    
    //Liberando a Memoria
    printf("\n\n");
    printf("=====================================\n");
    printf("           MEMÓRIA LIBERADA           \n");
    printf("=====================================\n");
    printf("\n");
    LiberaMem(territory);


    return 0;
}
